/*
 * Reformon debate screen (milestone 2 UI + milestone 3 content).
 *
 * A self-contained GBA screen in the style of src/diploma.c: one full-screen
 * text window over a solid backdrop. The debate rules come from
 * overlay/src/reformon/debate.c; the Wittenberg data comes from
 * overlay/src/reformon/wittenberg.c.
 *
 * Layout: text only (standing bars, menus, exchange log, evidence journal,
 * source pages) so the first playable needs no new graphics.
 *
 * Rules of the screen:
 *  - A: select / advance, B: back or concede, START: evidence journal.
 *  - The truth panel is always shown at the end and cannot be skipped.
 *  - Both outcomes write VAR_RESULT and return to the overworld.
 */

#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "gflib.h"
#include "graphics.h"
#include "main.h"
#include "menu.h"
#include "new_menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "quest_log.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/songs.h"

#include "reformon/wittenberg.h"

enum {
    BG_TEXT = 0,
    BG_BACKDROP = 1
};

enum {
    WIN_TEXT = 0,
    WIN_COUNT
};

enum {
    UI_INIT = 0,
    UI_TITLE,
    UI_MENU,
    UI_EVIDENCE,
    UI_CONCEDE,
    UI_JOURNAL,
    UI_PAGES,
    UI_TRUTH,
    UI_EXIT
};

#define RF_AFTER_EXCHANGE 0xFF
#define RF_MAX_PAGES 8
#define RF_PAGE_LEN 384
#define RF_WRAP_LEN 640
#define RF_LINE_MAX_W 222
#define RF_NO_EVIDENCE 0xFF

static const u8 sS0[] = _("Thesis 1: Repent");
static const u8 sS1[] = _("Thesis 27: The coin");
static const u8 sS2[] = _("Thesis 82: Empty purgatory");
static const u8 sS3[] = _("Ninety-five Theses");
static const u8 sS4[] = _("Instructio summaria");
static const u8 sS5[] = _("Matthew 4:17");
static const u8 sS6[] = _("Reliable");
static const u8 sS7[] = _("Contested");
static const u8 sS8[] = _("Weak");
static const u8 sS9[] = _("LUTHER Cred ");
static const u8 sS10[] = _("       Comp ");
static const u8 sS11[] = _("TETZEL Cred ");
static const u8 sS12[] = _("       Comp ");
static const u8 sS13[] = _("Momentum ");
static const u8 sS14[] = _("  Exchange ");
static const u8 sS15[] = _("/");
static const u8 sS16[] = _("DEBATE: INDULGENCES");
static const u8 sS17[] = _("Wittenberg, 1517. (FICT meeting)");
static const u8 sS18[] = _("A: choose an argument");
static const u8 sS19[] = _("B: concede the exchange");
static const u8 sS20[] = _("START: evidence journal");
static const u8 sS21[] = _("Press A to begin.");
static const u8 sS22[] = _("No argument left. Press B to concede.");
static const u8 sS23[] = _(". ");
static const u8 sS24[] = _(" (");
static const u8 sS25[] = _(")");
static const u8 sS26[] = _("A: speak  START: journal  B: concede");
static const u8 sS27[] = _("Cite for ");
static const u8 sS28[] = _(":");
static const u8 sS29[] = _(" No evidence");
static const u8 sS30[] = _(". ");
static const u8 sS31[] = _(" (");
static const u8 sS32[] = _(")");
static const u8 sS33[] = _("A: speak  B: back");
static const u8 sS34[] = _("Concede this exchange?");
static const u8 sS35[] = _("A: yes  B: no");
static const u8 sS36[] = _("EVIDENCE ");
static const u8 sS37[] = _(" OF ");
static const u8 sS38[] = _(", ");
static const u8 sS39[] = _("Reliability: ");
static const u8 sS40[] = _("A: source page  B: back");
static const u8 sS41[] = _("A: excerpt  LEFT/RIGHT: next");
static const u8 sS42[] = _("WHAT DID THIS DEBATE PROVE?");
static const u8 sS43[] = _("A: continue");
static const u8 sS44[] = _("HISTORICAL RECORD");
static const u8 sS45[] = _("A: continue");
static const u8 sS46[] = _("CLAIM ASSESSMENT");
static const u8 sS47[] = _("A: continue");
static const u8 sS48[] = _("Winning a debate does not establish");
static const u8 sS49[] = _("the truth of a claim.");
static const u8 sS50[] = _("A: return to Wittenberg");
static const u8 sS51[] = _("LUTHER");
static const u8 sS52[] = _("TETZEL");
static const u8 sS53[] = _("I concede this exchange. I will listen first.");
static const u8 sS54[] = _("Tetzel has nothing more to say and yields the floor.");
static const u8 sS55[] = _("LUTHER");
static const u8 sS56[] = _("TETZEL");
static const u8 sS57[] = _("Cited: ");
static const u8 sS58[] = _("TETZEL replies:");
static const u8 sS59[] = _("LUTHER answers:");
static const u8 sS60[] = _("That evidence does not support this claim.");
static const u8 sS61[] = _("The reply weakens that evidence.");
static const u8 sS62[] = _("You concede.");
static const u8 sS63[] = _("Tetzel concedes.");
static const u8 sS64[] = _("The exchange is a draw.");
static const u8 sS65[] = _("You win the exchange.");
static const u8 sS66[] = _("You lose the exchange.");
static const u8 sS67[] = _("Tetzel wins the exchange.");
static const u8 sS68[] = _("Tetzel loses the exchange.");
static const u8 sS69[] = _("A: continue");

static const u8 sTxtNL[] = _("\n");
static const u8 sTxtEq[] = _("=");
static const u8 sTxtMinus[] = _("-");
static const u8 sTxtCursor[] = _(">");
static const u8 sTxtSpace[] = _(" ");

static const u8 *const sArgLabels[] = {
    sS0,
    sS1,
    sS2
};

static const u8 *const sEvidenceLabels[] = {
    sS3,
    sS4,
    sS5
};

static const u8 *const sReliabilityNames[] = {
    sS6,
    sS7,
    sS8
};

static const u16 sBackdropPal[16] = {
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9)
};

static const ALIGNED(4) u8 sTextColors[3] = {0, 2, 3};

static const struct BgTemplate sBgTemplates[] = {
    {
        .bg = BG_TEXT,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 1,
    }, {
        .bg = BG_BACKDROP,
        .charBaseIndex = 1,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    }
};

static const struct WindowTemplate sWindowTemplates[WIN_COUNT + 1] = {
    [WIN_TEXT] = {
        .bg = BG_TEXT,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 20,
        .paletteNum = 15,
        .baseBlock = 0x001
    },
    [WIN_COUNT] = DUMMY_WIN_TEMPLATE
};

static u16 *sBackdropMap;

typedef struct {
    u8 state;
    u8 initState;
    u8 menuSel;
    u8 evSel;
    u8 journalIdx;
    u8 journalSub;
    u8 truthPage;
    u8 pageIdx;
    u8 pageCount;
    u8 pagesAfter;
    u8 argCount;
    u8 evCount;
    u8 argIndices[RF_MAX_ARGS];
    u8 evIndices[RF_MAX_EVIDENCE + 1];
    u8 buf[RF_PAGE_LEN];
    u8 wrap[RF_WRAP_LEN];
    u8 pages[RF_MAX_PAGES][RF_PAGE_LEN];
    RfDebateConfig config;
    RfDebate debate;
} RfUiState;

/* The UI state and the backdrop tilemap live on the heap (EWRAM). The linker
 * script only places src/*.o(ewram_data) in EWRAM, not subdirectory objects,
 * so fixed EWRAM_DATA arrays here would overflow IWRAM. */
static RfUiState *sUiPtr;
#define sUi (*sUiPtr)

static void Task_Debate(u8 taskId);
static void CB2_Debate(void);

static void VBlankCB_Debate(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void Reformon_StartDebate(void)
{
    u8 *block;

    QuestLog_CutRecording();
    LockPlayerFieldControls();

    block = AllocZeroed(sizeof(RfUiState) + 0x804);
    sUiPtr = (RfUiState *)block;
    sBackdropMap = (u16 *)(block + ((sizeof(RfUiState) + 3) & ~3));
    sUi.state = UI_INIT;
    sUi.initState = 0;
    sUi.config = gReformonWittenbergDebate;
    sUi.config.collected_evidence = VarGet(VAR_MAP_SCENE_PALLET_TOWN_OAK);
    rf_debate_init(&sUi.debate, &sUi.config);

    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetTasks();
    ScanlineEffect_Stop();

    CreateTask(Task_Debate, 0);
    SetMainCallback2(CB2_Debate);
}

static void CB2_Debate(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

/* ---------- small text helpers ---------- */

static u8 *AppendNum(u8 *p, s32 value)
{
    if (value < 0) {
        p = StringAppend(p, sTxtMinus);
        value = -value;
    }
    return ConvertIntToDecimalStringN(p, value, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static u8 *AppendBar(u8 *p, s32 value)
{
    int i;
    int filled = value / 10;

    if (filled < 0)
        filled = 0;
    if (filled > 10)
        filled = 10;
    for (i = 0; i < 10; i++)
        p = StringAppend(p, i < filled ? sTxtEq : sTxtMinus);
    return p;
}

/* Two lines per side: Cred and Comp bars with values. Five lines in total. */
static u8 *AppendStanding(u8 *p)
{
    const RfDebate *d = &sUi.debate;

    p = StringAppend(p, sS9);
    p = AppendBar(p, d->side[RF_SIDE_PLAYER].credibility);
    p = StringAppend(p, sTxtSpace);
    p = AppendNum(p, d->side[RF_SIDE_PLAYER].credibility);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS10);
    p = AppendBar(p, d->side[RF_SIDE_PLAYER].composure);
    p = StringAppend(p, sTxtSpace);
    p = AppendNum(p, d->side[RF_SIDE_PLAYER].composure);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS11);
    p = AppendBar(p, d->side[RF_SIDE_OPPONENT].credibility);
    p = StringAppend(p, sTxtSpace);
    p = AppendNum(p, d->side[RF_SIDE_OPPONENT].credibility);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS12);
    p = AppendBar(p, d->side[RF_SIDE_OPPONENT].composure);
    p = StringAppend(p, sTxtSpace);
    p = AppendNum(p, d->side[RF_SIDE_OPPONENT].composure);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS13);
    p = AppendNum(p, d->momentum);
    p = StringAppend(p, sS14);
    p = AppendNum(p, d->exchange);
    p = StringAppend(p, sS15);
    p = AppendNum(p, d->config->max_exchanges);
    p = StringAppend(p, sTxtNL);
    return p;
}

/* Advance in pixels for one glyph in FONT_NORMAL. */
static s32 CharPx(u8 c)
{
    u8 b[2];
    s32 spacing = GetFontAttribute(FONT_NORMAL, FONTATTR_LETTER_SPACING);

    b[0] = c;
    b[1] = EOS;
    return GetStringWidth(FONT_NORMAL, b, spacing) + spacing;
}

/*
 * The text printer does not wrap lines by itself (message boxes in FireRed
 * carry explicit line breaks), so wrap at word boundaries here. Existing
 * CHAR_NEWLINE characters are kept as forced breaks.
 */
static void WrapText(const u8 *text, u8 *out)
{
    const u8 *s = text;
    u8 *o = out;
    s32 lineW = 0;

    while (*s != EOS && o < out + RF_WRAP_LEN - 4) {
        if (*s == CHAR_NEWLINE || *s == CHAR_SPACE) {
            if (*s == CHAR_NEWLINE)
                lineW = 0;
            *o++ = *s++;
            continue;
        }
        {
            const u8 *w = s;
            s32 wW = 0;

            while (*w != EOS && *w != CHAR_NEWLINE && *w != CHAR_SPACE) {
                wW += CharPx(*w);
                w++;
            }
            if (lineW > 0 && lineW + wW > RF_LINE_MAX_W) {
                if (o > out && *(o - 1) == CHAR_SPACE)
                    *(o - 1) = CHAR_NEWLINE;
                else
                    *o++ = CHAR_NEWLINE;
                lineW = 0;
            }
            while (s < w) {
                lineW += CharPx(*s);
                *o++ = *s++;
            }
        }
    }
    *o = EOS;
}

static void DrawText(const u8 *text)
{
    WrapText(text, sUi.wrap);
    FillWindowPixelBuffer(WIN_TEXT, PIXEL_FILL(0));
    AddTextPrinterParameterized3(WIN_TEXT, FONT_NORMAL, 8, 4, sTextColors, 0, sUi.wrap);
    PutWindowTilemap(WIN_TEXT);
    CopyWindowToVram(WIN_TEXT, COPYWIN_FULL);
}

/* ---------- screen building ---------- */

static void DrawTitle(void)
{
    u8 *p = sUi.buf;

    p = StringCopy(p, sS16);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS17);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS18);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS19);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS20);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS21);
    DrawText(sUi.buf);
}

static void BuildArgList(void)
{
    sUi.argCount = rf_debate_available_args(&sUi.debate, RF_SIDE_PLAYER, sUi.argIndices, ARRAY_COUNT(sUi.argIndices));
    if (sUi.menuSel >= sUi.argCount)
        sUi.menuSel = sUi.argCount ? sUi.argCount - 1 : 0;
}

static void DrawMenu(void)
{
    u8 *p = sUi.buf;
    u8 i;

    *p = EOS; /* AppendStanding appends, so start with an empty buffer. */

    p = AppendStanding(p);
    p = StringAppend(p, sTxtNL);
    if (sUi.argCount == 0) {
        p = StringAppend(p, sS22);
        DrawText(sUi.buf);
        return;
    }
    for (i = 0; i < sUi.argCount; i++) {
        u8 ai = sUi.argIndices[i];

        p = StringAppend(p, i == sUi.menuSel ? sTxtCursor : sTxtSpace);
        p = AppendNum(p, ai + 1);
        p = StringAppend(p, sS23);
        p = StringAppend(p, sArgLabels[ai]);
        p = StringAppend(p, sS24);
        p = AppendNum(p, sUi.debate.side[RF_SIDE_PLAYER].arg_uses[ai]);
        p = StringAppend(p, sS25);
        p = StringAppend(p, sTxtNL);
    }
    p = StringAppend(p, sS26);
    DrawText(sUi.buf);
}

static void EnterMenu(void)
{
    sUi.state = UI_MENU;
    BuildArgList();
    DrawMenu();
}

static void BuildEvList(void)
{
    u8 i;
    u8 n = 0;

    sUi.evIndices[n++] = RF_NO_EVIDENCE;
    for (i = 0; i < sUi.config.evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (rf_debate_evidence_left(&sUi.debate, i) > 0)
            sUi.evIndices[n++] = i;
    }
    sUi.evCount = n;
    sUi.evSel = 0;
}

static void DrawEvidenceMenu(void)
{
    u8 *p = sUi.buf;
    u8 i;

    *p = EOS; /* AppendStanding appends, so start with an empty buffer. */

    p = AppendStanding(p);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS27);
    p = StringAppend(p, sArgLabels[sUi.argIndices[sUi.menuSel]]);
    p = StringAppend(p, sS28);
    p = StringAppend(p, sTxtNL);
    for (i = 0; i < sUi.evCount; i++) {
        u8 ei = sUi.evIndices[i];

        p = StringAppend(p, i == sUi.evSel ? sTxtCursor : sTxtSpace);
        if (ei == RF_NO_EVIDENCE) {
            p = StringAppend(p, sS29);
        } else {
            p = AppendNum(p, ei + 1);
            p = StringAppend(p, sS30);
            p = StringAppend(p, sEvidenceLabels[ei]);
            p = StringAppend(p, sS31);
            p = AppendNum(p, rf_debate_evidence_left(&sUi.debate, ei));
            p = StringAppend(p, sS32);
        }
        p = StringAppend(p, sTxtNL);
    }
    p = StringAppend(p, sS33);
    DrawText(sUi.buf);
}

static void DrawConcede(void)
{
    u8 *p = sUi.buf;

    *p = EOS; /* AppendStanding appends, so start with an empty buffer. */

    p = AppendStanding(p);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS34);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS35);
    DrawText(sUi.buf);
}

static void DrawJournal(void)
{
    const RfEvidence *e = &sUi.config.evidence[sUi.journalIdx];
    u8 *p = sUi.buf;

    p = StringAppend(p, sS36);
    p = AppendNum(p, sUi.journalIdx + 1);
    p = StringAppend(p, sS37);
    p = AppendNum(p, sUi.config.evidence_count);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, e->title);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, e->author);
    p = StringAppend(p, sS38);
    p = StringAppend(p, e->date);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sS39);
    p = StringAppend(p, sReliabilityNames[e->reliability]);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sTxtNL);
    if (sUi.journalSub == 0) {
        p = StringAppend(p, e->game_text);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS40);
    } else {
        p = StringAppend(p, e->citation);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS41);
    }
    DrawText(sUi.buf);
}

static void DrawTruthPage(void)
{
    const RfTruthPanel *t = sUi.debate.config->truth;
    u8 *p = sUi.buf;

    switch (sUi.truthPage) {
    case 0:
        p = StringCopy(p, sS42);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, rf_debate_result_line(&sUi.debate));
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS43);
        break;
    case 1:
        p = StringCopy(p, sS44);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, t->historical_record);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS45);
        break;
    case 2:
        p = StringCopy(p, sS46);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, t->claim_assessment);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS47);
        break;
    default:
        p = StringCopy(p, sS48);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS49);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS50);
        break;
    }
    DrawText(sUi.buf);
}

/* Build the pages that describe the last exchange. */
static void BuildExchangePages(void)
{
    const RfDebate *d = &sUi.debate;
    const RfExchange *r = &d->last;
    u8 *page;
    u8 *p;

    sUi.pageCount = 0;

    /* Page 1: who spoke and what was said. */
    page = sUi.pages[sUi.pageCount++];
    if (r->result == RF_EXCHANGE_CONCESSION) {
        p = StringCopy(page, r->actor == RF_SIDE_PLAYER ? sS51 : sS52);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, r->actor == RF_SIDE_PLAYER
            ? sS53
            : sS54);
    } else {
        const RfArgument *arg = (r->actor == RF_SIDE_PLAYER)
            ? &sUi.config.player_args[r->arg_index]
            : &sUi.config.opp_args[r->arg_index];

        p = StringCopy(page, r->actor == RF_SIDE_PLAYER ? sS55 : sS56);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, arg->text);
    }
    if (r->evidence_index >= 0) {
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, sS57);
        p = StringAppend(p, sUi.config.evidence[r->evidence_index].title);
    }

    /* Page 2: the reply of the defender. */
    if (r->counter_index != 0xFF) {
        const RfCounter *k = &sUi.config.counters[r->counter_index];

        page = sUi.pages[sUi.pageCount++];
        p = StringCopy(page, r->actor == RF_SIDE_PLAYER ? sS58 : sS59);
        p = StringAppend(p, sTxtNL);
        p = StringAppend(p, k->text);
        if (r->evidence_misused) {
            p = StringAppend(p, sTxtNL);
            p = StringAppend(p, sS60);
        } else if (r->evidence_reduced) {
            p = StringAppend(p, sTxtNL);
            p = StringAppend(p, sS61);
        }
    }

    /* Page 3: result and standing after the exchange. */
    page = sUi.pages[sUi.pageCount++];
    if (r->result == RF_EXCHANGE_CONCESSION)
        p = StringCopy(page, r->actor == RF_SIDE_PLAYER ? sS62 : sS63);
    else if (r->result == RF_EXCHANGE_DRAWN)
        p = StringCopy(page, sS64);
    else if (r->actor == RF_SIDE_PLAYER)
        p = StringCopy(page, r->result == RF_EXCHANGE_WON ? sS65 : sS66);
    else
        p = StringCopy(page, r->result == RF_EXCHANGE_WON ? sS67 : sS68);
    p = StringAppend(p, sTxtNL);
    p = AppendStanding(p);
    p = StringAppend(p, sS69);
}

static void ShowExchangePages(void)
{
    BuildExchangePages();
    sUi.pagesAfter = RF_AFTER_EXCHANGE;
    sUi.pageIdx = 0;
    sUi.state = UI_PAGES;
    DrawText(sUi.pages[0]);
}

static void RunOpponent(void)
{
    rf_debate_opponent_act(&sUi.debate);
    PlaySE(SE_SELECT);
    ShowExchangePages();
}

static void AfterExchange(void)
{
    if (sUi.debate.outcome != RF_OUTCOME_ONGOING) {
        sUi.state = UI_TRUTH;
        sUi.truthPage = 0;
        DrawTruthPage();
    } else if (rf_debate_active(&sUi.debate) == RF_SIDE_PLAYER) {
        EnterMenu();
    } else {
        RunOpponent();
    }
}

/* ---------- main task ---------- */

static void DebateInitScreen(void)
{
    void *vram = (void *)VRAM;
    u32 *tile;
    int i;

    DmaClearLarge16(3, vram, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    SetBgTilemapBuffer(BG_BACKDROP, sBackdropMap);
    ShowBg(BG_TEXT);
    ShowBg(BG_BACKDROP);
    FillBgTilemapBufferRect_Palette0(BG_TEXT, 0, 0, 0, 30, 20);
    FillBgTilemapBufferRect_Palette0(BG_BACKDROP, 0, 0, 0, 30, 20);

    /* Backdrop tile: solid 4bpp tile using colour index 1. */
    tile = (u32 *)(VRAM + 0x4000);
    for (i = 0; i < 8; i++)
        tile[i] = 0x11111111;

    LoadPalette(sBackdropPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    CopyBgTilemapBufferToVram(BG_BACKDROP);
}

static void Task_DebateInit(u8 taskId)
{
    switch (sUi.initState) {
    case 0:
        SetVBlankCallback(NULL);
        break;
    case 1:
        DebateInitScreen();
        break;
    case 2:
        SetVBlankCallback(VBlankCB_Debate);
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    default:
        if (gPaletteFade.active)
            break;
        sUi.state = UI_TITLE;
        DrawTitle();
        return;
    }
    sUi.initState++;
    (void)taskId;
}

static void Task_DebateExit(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    gSpecialVar_Result = (sUi.debate.outcome == RF_OUTCOME_VICTORY)
        ? RF_SCRIPT_RESULT_VICTORY
        : RF_SCRIPT_RESULT_DEFEAT;
    Free(sUiPtr);
    sUiPtr = NULL;
    sBackdropMap = NULL;
    SetMainCallback2(CB2_ReturnToFieldContinueScript);
}

static void Task_Debate(u8 taskId)
{
    switch (sUi.state) {
    case UI_INIT:
        Task_DebateInit(taskId);
        if (sUi.state == UI_TITLE) {
            /* Title is drawn; keep running. */
        }
        break;
    case UI_TITLE:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            AfterExchange();
        }
        break;
    case UI_MENU:
        if (sUi.argCount != 0) {
            if (JOY_NEW(DPAD_UP)) {
                PlaySE(SE_SELECT);
                sUi.menuSel = (sUi.menuSel == 0) ? sUi.argCount - 1 : sUi.menuSel - 1;
                DrawMenu();
                break;
            }
            if (JOY_NEW(DPAD_DOWN)) {
                PlaySE(SE_SELECT);
                sUi.menuSel = (sUi.menuSel + 1) % sUi.argCount;
                DrawMenu();
                break;
            }
            if (JOY_NEW(A_BUTTON)) {
                PlaySE(SE_SELECT);
                BuildEvList();
                sUi.state = UI_EVIDENCE;
                DrawEvidenceMenu();
                break;
            }
            if (JOY_NEW(START_BUTTON)) {
                PlaySE(SE_SELECT);
                sUi.journalIdx = 0;
                sUi.journalSub = 0;
                sUi.state = UI_JOURNAL;
                DrawJournal();
                break;
            }
        }
        if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.state = UI_CONCEDE;
            DrawConcede();
        }
        break;
    case UI_EVIDENCE:
        if (JOY_NEW(DPAD_UP)) {
            PlaySE(SE_SELECT);
            sUi.evSel = (sUi.evSel == 0) ? sUi.evCount - 1 : sUi.evSel - 1;
            DrawEvidenceMenu();
        } else if (JOY_NEW(DPAD_DOWN)) {
            PlaySE(SE_SELECT);
            sUi.evSel = (sUi.evSel + 1) % sUi.evCount;
            DrawEvidenceMenu();
        } else if (JOY_NEW(A_BUTTON)) {
            u8 ei = sUi.evIndices[sUi.evSel];
            s8 ev = (ei == RF_NO_EVIDENCE) ? -1 : (s8)ei;

            PlaySE(SE_SELECT);
            if (rf_debate_player_act(&sUi.debate, sUi.argIndices[sUi.menuSel], ev))
                ShowExchangePages();
            else
                EnterMenu();
        } else if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            EnterMenu();
        }
        break;
    case UI_CONCEDE:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            if (rf_debate_player_concede(&sUi.debate))
                ShowExchangePages();
            else
                AfterExchange();
        } else if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            if (sUi.argCount == 0) {
                BuildArgList();
            }
            sUi.state = UI_MENU;
            DrawMenu();
        }
        break;
    case UI_JOURNAL:
        if (JOY_NEW(DPAD_LEFT)) {
            PlaySE(SE_SELECT);
            sUi.journalIdx = (sUi.journalIdx == 0) ? sUi.config.evidence_count - 1 : sUi.journalIdx - 1;
            DrawJournal();
        } else if (JOY_NEW(DPAD_RIGHT)) {
            PlaySE(SE_SELECT);
            sUi.journalIdx = (sUi.journalIdx + 1) % sUi.config.evidence_count;
            DrawJournal();
        } else if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.journalSub ^= 1;
            DrawJournal();
        } else if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.state = UI_MENU;
            DrawMenu();
        }
        break;
    case UI_PAGES:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.pageIdx++;
            if (sUi.pageIdx >= sUi.pageCount) {
                AfterExchange();
            } else {
                DrawText(sUi.pages[sUi.pageIdx]);
            }
        }
        break;
    case UI_TRUTH:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.truthPage++;
            if (sUi.truthPage > 3) {
                sUi.state = UI_EXIT;
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            } else {
                DrawTruthPage();
            }
        }
        break;
    case UI_EXIT:
        Task_DebateExit(taskId);
        break;
    }
}
