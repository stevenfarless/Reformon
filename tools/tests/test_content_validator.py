#!/usr/bin/env python3
"""Tests for tools/validate_content.py.

Each test copies the shipped content into a temporary directory, breaks one
rule, and checks that the validator reports it. Needs no ROM or compiler.
Run with: python3 -m unittest discover -s tools/tests -v
"""

import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS_DIR = Path(__file__).resolve().parents[1]
REPO_ROOT = TOOLS_DIR.parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import validate_content as content  # noqa: E402

VALIDATOR = TOOLS_DIR / "validate_content.py"
CONTENT_FILES = (
    "overlay/include/reformon/debate.h",
    "overlay/include/reformon/wittenberg.h",
    "overlay/src/reformon/wittenberg.c",
    "overlay/src/reformon/debate_ui.c",
    "docs/HISTORICAL_SOURCES.md",
    "overlay/data/maps/PalletTown/map.json",
    "overlay/data/maps/PalletTown/scripts.inc",
    "overlay/data/maps/PalletTown/text.inc",
    "overlay/include/constants/event_objects.h",
    "overlay/include/constants/songs.h",
)
WITTENBERG = "overlay/src/reformon/wittenberg.c"
MAP_JSON = "overlay/data/maps/PalletTown/map.json"
SCRIPTS = "overlay/data/maps/PalletTown/scripts.inc"
TEXT = "overlay/data/maps/PalletTown/text.inc"


class ContentValidatorTests(unittest.TestCase):
    def make_root(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        for name in CONTENT_FILES:
            target = root / name
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(REPO_ROOT / name, target)
        return root

    def mutate(self, root, name, old, new, count=1):
        path = root / name
        text = path.read_text(encoding="utf-8")
        self.assertIn(old, text)
        path.write_text(text.replace(old, new, count), encoding="utf-8")

    def errors(self, root):
        errors, _stats = content.validate_content(root)
        return errors

    def assert_error(self, errors, needle):
        self.assertTrue(
            any(needle in error for error in errors),
            f"expected an error containing {needle!r}, got {errors!r}",
        )

    def test_shipped_content_passes(self):
        errors, stats = content.validate_content(REPO_ROOT)
        self.assertEqual(errors, [])
        self.assertEqual(stats["player_arguments"], 3)
        self.assertEqual(stats["opponent_arguments"], 3)
        self.assertEqual(stats["counters"], 5)
        self.assertEqual(stats["evidence_records"], 4)
        self.assertEqual(stats["audience_groups"], 3)
        self.assertEqual(stats["dialogue_labels"], 12)

    def test_struct_field_drift_is_caught(self):
        root = self.make_root()
        self.mutate(
            root,
            "overlay/include/reformon/debate.h",
            "    const char *citation; /* Key and section from docs/HISTORICAL_SOURCES.md; never on screen. */\n",
            "",
        )
        errors = self.errors(root)
        self.assertTrue(
            any("expected 18" in error for error in errors), errors
        )

    def test_duplicate_id_fails(self):
        root = self.make_root()
        self.mutate(root, WITTENBERG, '"arg_theses_27"', '"arg_theses_1"')
        self.assert_error(self.errors(root), "duplicate id 'arg_theses_1'")

    def test_unknown_citation_key_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            '"(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), thesis 27;',
            '"(WA-99) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), thesis 27;',
        )
        self.assert_error(self.errors(root), "citation key (WA-99) is not in docs/HISTORICAL_SOURCES.md")

    def test_citation_needs_section_reference(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            '"(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), thesis 82; WA 1:233-238; English: LW 31:25-33."',
            '"(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum."',
        )
        self.assert_error(self.errors(root), "needs a section or page reference")

    def test_missing_citation_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            'static const u8 sStr45[] = _("(WA-95) Luther, Disputatio pro declaratione virtutis indulgentiarum (1517), thesis 27; WA 1:233-238; English: LW 31:25-33.");',
            'static const u8 sStr45[] = _("");',
        )
        self.assert_error(self.errors(root), "argument arg_theses_27 (Luther): missing citation")

    def test_missing_evidence_metadata_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            'static const u8 sStr22[] = _("Albrecht of Mainz");',
            'static const u8 sStr22[] = _("");',
        )
        self.assert_error(
            self.errors(root),
            "evidence record ev_albrecht_instructio_1517: missing author",
        )

    def test_invalid_reliability_fails(self):
        root = self.make_root()
        path = root / WITTENBERG
        text = path.read_text(encoding="utf-8")
        path.write_text(text.replace("RF_RELIABILITY_FIRM", "7", 1), encoding="utf-8")
        self.assert_error(self.errors(root), "invalid reliability 7")

    def test_evidence_must_support_player_argument_category(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "        RF_CAT_BIT(RF_CAT_SCRIPTURAL),\n        4, 1, 0,",
            "        RF_CAT_BIT(RF_CAT_PATRISTIC),\n        4, 1, 0,",
        )
        self.assert_error(
            self.errors(root),
            "evidence record ev_matthew_4_17: supports no argument category the player uses",
        )

    def test_argument_without_counter_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "        RF_CAT_PATRISTIC, 2, 0, RF_SRC_DOC, (const char *)sStr54,\n"
            "        RF_SIDE_OPPONENT,\n"
            "        RF_CAT_BIT(RF_CAT_POLEMICAL), 0",
            "        RF_CAT_PATRISTIC, 2, 0, RF_SRC_DOC, (const char *)sStr54,\n"
            "        RF_SIDE_OPPONENT,\n"
            "        0, 0",
        )
        errors = self.errors(root)
        self.assert_error(
            errors, "argument arg_theses_82: no Tetzel counter answers this argument"
        )
        self.assert_error(errors, "must answer at least one category or tag")

    def test_stale_intentional_gap_entry_fails(self):
        root = self.make_root()
        content.INTENTIONAL_COUNTER_GAPS["arg_theses_1"] = "test gap"
        self.addCleanup(content.INTENTIONAL_COUNTER_GAPS.pop, "arg_theses_1", None)
        self.assert_error(
            self.errors(root),
            "INTENTIONAL_COUNTER_GAPS lists arg_theses_1, but that argument has a counter",
        )

    def test_dialogue_source_tag_fails(self):
        root = self.make_root()
        self.mutate(root, TEXT, '"Wittenberg, 1517.\\p"', '"Wittenberg, 1517 (DOC).\\p"')
        self.assert_error(self.errors(root), "source tag (DOC) appears on screen")

    def test_dialogue_citation_key_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            TEXT,
            '"A small Saxon town with\\na new university.\\p"',
            '"A small Saxon town (WA-95) with\\na new university.\\p"',
        )
        self.assert_error(self.errors(root), "citation key (WA-95) appears on screen")

    def test_dialogue_stage_direction_fails(self):
        root = self.make_root()
        self.mutate(root, TEXT, '"Wittenberg, 1517.\\p"', '"Wittenberg, 1517. [sunrise]\\p"')
        self.assert_error(self.errors(root), "bracketed stage direction")

    def test_dialogue_banned_anachronistic_term_fails(self):
        root = self.make_root()
        self.mutate(root, TEXT, '"Wittenberg, 1517.\\p"', '"Wittenberg, 1517. A Protestant town.\\p"')
        self.assert_error(self.errors(root), "banned anachronistic term 'Protestant'")

    def test_debate_speech_is_checked_too(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "The whole life is repentance.",
            "The whole life is Protestant.",
        )
        self.assert_error(self.errors(root), "banned anachronistic term 'Protestant'")

    def test_message_box_three_lines_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            TEXT,
            '"A small Saxon town with\\na new university.\\p"',
            '"A small Saxon town with\\na new university\\nand more.\\p"',
        )
        self.assert_error(self.errors(root), "3 lines (the box shows 2 lines per page)")

    def test_message_box_long_line_fails(self):
        root = self.make_root()
        self.mutate(
            root,
            TEXT,
            '"A small Saxon town with\\na new university.\\p"',
            '"A small Saxon town with a very long line that does not fit.\\p"',
        )
        self.assert_error(self.errors(root), "line is 59 characters (max 36)")

    def test_map_dialogue_must_end_with_terminator(self):
        root = self.make_root()
        self.mutate(root, TEXT, '"The chest is getting heavy.$"', '"The chest is getting heavy."')
        self.assert_error(self.errors(root), "text must end with '$'")

    def test_coverage_mask_must_use_all_evidence_records(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "(1u << RF_EV_95_THESES) | (1u << RF_EV_ALBRECHT_INSTRUCTION) | (1u << RF_EV_MATTHEW_4_17) | (1u << RF_EV_COIN_RHYME),",
            "(1u << RF_EV_95_THESES) | (1u << RF_EV_ALBRECHT_INSTRUCTION),",
        )
        self.assert_error(
            self.errors(root),
            "collected_evidence should start with every evidence record collected",
        )

    def test_max_exchanges_range_is_checked(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "    {28, 22, 0},\n    {26, 24, 0},\n    7,\n    sAudience,",
            "    {28, 22, 0},\n    {26, 24, 0},\n    0,\n    sAudience,",
        )
        self.assert_error(self.errors(root), "max_exchanges 0 is outside")

    def test_audience_group_rules(self):
        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PATRISTIC),\n"
            "        RF_CAT_BIT(RF_CAT_SCHOLASTIC)\n",
            "        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PATRISTIC),\n"
            "        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_SCHOLASTIC)\n",
        )
        self.assert_error(
            self.errors(root), "cannot both like and dislike the same category"
        )

        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            "        RF_CAT_BIT(RF_CAT_SCRIPTURAL) | RF_CAT_BIT(RF_CAT_PASTORAL),\n"
            "        RF_CAT_BIT(RF_CAT_SCHOLASTIC) | RF_CAT_BIT(RF_CAT_POLEMICAL)\n",
            "        0,\n        0\n",
        )
        self.assert_error(
            self.errors(root), "must like or dislike at least one category"
        )

        root = self.make_root()
        self.mutate(root, WITTENBERG, 'static const u8 sStr66[] = _("Students");', 'static const u8 sStr66[] = _("");')
        self.assert_error(self.errors(root), "audience group aud_students: missing name")

        root = self.make_root()
        self.mutate(
            root,
            WITTENBERG,
            'static const u8 sStr67[] = _("Townsfolk");',
            'static const u8 sStr67[] = _("Townsfolk (DOC)");',
        )
        errors = self.errors(root)
        self.assert_error(errors, "audience group aud_townsfolk name: source tag (DOC) appears on screen")

        root = self.make_root()
        self.mutate(root, WITTENBERG, "    ARRAY_COUNT(sAudience)\n};", "    2\n};")
        self.assert_error(
            self.errors(root), "audience_count is 2, but sAudience has 3 entries"
        )

    def test_challenge_requires_a_contested_record(self):
        root = self.make_root()
        self.mutate(root, WITTENBERG, "        RF_RELIABILITY_CONTESTED,\n", "        RF_RELIABILITY_FIRM,\n")
        self.assert_error(
            self.errors(root),
            "no evidence record is contested, but a counter can challenge evidence",
        )

    def test_map_references_are_checked(self):
        root = self.make_root()
        self.mutate(root, MAP_JSON, '"OBJ_EVENT_GFX_WOMAN_1"', '"OBJ_EVENT_GFX_NOBODY"')
        self.assert_error(self.errors(root), "unknown graphics_id 'OBJ_EVENT_GFX_NOBODY'")

        root = self.make_root()
        self.mutate(root, MAP_JSON, '"MUS_RF_OVERWORLD"', '"MUS_NOWHERE"')
        self.assert_error(self.errors(root), "music 'MUS_NOWHERE' is not defined in songs.h")

        root = self.make_root()
        self.mutate(root, SCRIPTS, "Reformon_Text_OpeningTown", "Reformon_Text_Missing")
        self.assert_error(self.errors(root), "missing text label Reformon_Text_Missing")

        root = self.make_root()
        self.mutate(
            root,
            MAP_JSON,
            '"Reformon_Wittenberg_EventScript_Woman"',
            '"Reformon_EventScript_Nobody"',
        )
        self.assert_error(
            self.errors(root), "missing script label 'Reformon_EventScript_Nobody'"
        )

        root = self.make_root()
        self.mutate(root, SCRIPTS, "callnative Reformon_StartDebate", "callnative Reformon_Missing")
        self.assert_error(self.errors(root), "callnative Reformon_Missing has no C definition")

    def test_cli_exit_status(self):
        ok = subprocess.run(
            [sys.executable, str(VALIDATOR)],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(ok.returncode, 0, ok.stderr)
        self.assertIn("Content checks passed", ok.stdout)

        root = self.make_root()
        self.mutate(root, WITTENBERG, '"arg_theses_27"', '"arg_theses_1"')
        broken = subprocess.run(
            [sys.executable, str(VALIDATOR), "--root", str(root)],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertEqual(broken.returncode, 1)
        self.assertIn("content check(s) failed", broken.stderr)
        self.assertIn("duplicate id", broken.stderr)


if __name__ == "__main__":
    unittest.main()
