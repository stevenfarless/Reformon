/*
 * Reformon debate screen (milestone 2 UI + milestone 3 content).
 *
 * A self-contained GBA screen in the style of src/diploma.c: one full-screen
 * text window over a solid backdrop. The debate rules come from
 * overlay/src/reformon/debate.c; the Wittenberg data comes from
 * overlay/src/reformon/wittenberg.c.
 *
 * The screen shows an intro that states the goal, the two scores and the
 * evidence rule. Every argument and evidence entry fits on one screen; long
 * text is split into pages. Evidence that supports the chosen argument is
 * marked "supports" and selected first; citing other evidence asks for
 * confirmation because it weakens the case.
 *
 * Rules of the screen:
 *  - A: select / advance, B: back, START: evidence journal.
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
    UI_MENU,
    UI_EVIDENCE,
    UI_WARN,
    UI_JOURNAL,
    UI_PAGES,
    UI_EXIT
};

#define RF_AFTER_INTRO 0
#define RF_AFTER_EXCHANGE 1
#define RF_AFTER_EXIT 2
#define RF_MAX_PAGES 16
#define RF_PAGE_LEN 512
#define RF_WRAP_LEN 1024
#define RF_LINE_MAX_W 224
#define RF_BODY_LINES 5
#define RF_NO_EVIDENCE 0xFF

static const u8 sArg0[] = _("Thesis 1: Repent");
static const u8 sArg1[] = _("Thesis 27: The coin");
static const u8 sArg2[] = _("Thesis 82: Empty purgatory");

static const u8 sEv95[] = _("95 Theses");
static const u8 sEvInstr[] = _("Instructio");
static const u8 sEvMatt[] = _("Matthew 4:17");

static const u8 sRelFirm[] = _("Firm");
static const u8 sRelContested[] = _("Contested");
static const u8 sRelWeak[] = _("Weak");

static const u8 sTxtEmpty[] = _("");
static const u8 sTxtNL[] = _("\n");
static const u8 sTxtComma[] = _(", ");
static const u8 sTxtMinus[] = _("-");
static const u8 sTxtCursor[] = _("> ");
static const u8 sTxtIndent[] = _("  ");
static const u8 sTxtOpenParen[] = _(" (");
static const u8 sTxtCloseParen[] = _(")");
static const u8 sTxtUse[] = _(" use");
static const u8 sTxtUses[] = _(" uses");

static const u8 sTxtLuther[] = _("LUTHER");
static const u8 sTxtTetzel[] = _("TETZEL");
static const u8 sTxtTetzelReplies[] = _("TETZEL REPLIES");
static const u8 sTxtLutherAnswers[] = _("LUTHER ANSWERS");
static const u8 sTxtCred[] = _("  Credibility ");
static const u8 sTxtComp[] = _("  Composure ");
static const u8 sTxtExchange[] = _("Exchange ");
static const u8 sTxtOf[] = _(" of ");
static const u8 sTxtYourTurn[] = _(" - your turn");
static const u8 sTxtChooseArg[] = _("Choose an argument:");
static const u8 sTxtNoArgs[] = _("No arguments left.");
static const u8 sTxtAYield[] = _("A: yield the floor");
static const u8 sTxtMenuFoot[] = _("A: choose   START: evidence journal");
static const u8 sTxtCiteFor[] = _("Cite evidence for:");
static const u8 sTxtNoEvidence[] = _("No evidence");
static const u8 sTxtSupports[] = _(" - supports");
static const u8 sTxtNoSupport[] = _(" - no support");
static const u8 sTxtEvidenceFoot[] = _("A: cite   B: back   START: journal");
static const u8 sTxtAContinue[] = _("A: continue");
static const u8 sTxtASource[] = _("A: source   L/R: item   B: back");
static const u8 sTxtAExcerpt[] = _("A: excerpt   L/R: item   B: back");
static const u8 sTxtEvidence[] = _("EVIDENCE ");
static const u8 sTxtEvidenceJournal[] = _("EVIDENCE JOURNAL");
static const u8 sTxtSource[] = _("SOURCE");
static const u8 sTxtReliability[] = _("Reliability: ");
static const u8 sTxtJournalEmpty[] = _("No evidence collected.");
static const u8 sTxtBack[] = _("B: back");
static const u8 sTxtCited[] = _("Cited: ");
static const u8 sTxtSpace[] = _(" ");
static const u8 sTxtMisused[] = _("That evidence does not support this claim.");
static const u8 sTxtReduced[] = _("The reply weakens that evidence.");
static const u8 sTxtUnsupportedHead[] = _("UNSUPPORTED EVIDENCE");
static const u8 sTxtUnsupported1[] = _("That evidence does not support");
static const u8 sTxtUnsupported2[] = _("this argument. It will make");
static const u8 sTxtUnsupported3[] = _("your case weaker.");
static const u8 sTxtWarnFoot[] = _("A: cite anyway   B: go back");
static const u8 sTxtPlayerConcede[] = _("I have no more arguments. I yield the floor.");
static const u8 sTxtTetzelConcede[] = _("Tetzel has nothing more to say and yields the floor.");

static const u8 sIntroTitle[] = _("DEBATE AT WITTENBERG");
static const u8 sIntroYear[] = _("1517");
static const u8 sIntroVersus[] = _("Martin Luther  vs  Johann Tetzel");
static const u8 sIntroTopic[] = _("On the sale of indulgences");
static const u8 sANext[] = _("A: next");
static const u8 sANextBack[] = _("A: next   B: back");
static const u8 sABeginBack[] = _("A: begin the debate   B: back");
static const u8 sHowToWin[] = _("HOW TO WIN");
static const u8 sHow1[] = _("Pick an argument, then cite");
static const u8 sHow2[] = _("evidence that supports it.");
static const u8 sHow3[] = _("That makes your case stronger.");
static const u8 sHow4[] = _("Bring Tetzel's credibility or");
static const u8 sHow5[] = _("composure to 0; or lead after");
static const u8 sHow6[] = _(" exchanges. Tetzel wins a tie.");
static const u8 sYourScores[] = _("YOUR SCORES");
static const u8 sScore1[] = _("Credibility: the room's trust.");
static const u8 sScore2[] = _("Composure: calm under pressure.");
static const u8 sScore3[] = _("If either reaches 0, you lose.");
static const u8 sScore4[] = _("Unsupported evidence hurts you.");

static const u8 sResYouWin[] = _("YOU WIN THE EXCHANGE");
static const u8 sResYouLose[] = _("YOU LOSE THE EXCHANGE");
static const u8 sResTetzelWins[] = _("TETZEL WINS THE EXCHANGE");
static const u8 sResTetzelLoses[] = _("TETZEL LOSES THE EXCHANGE");
static const u8 sResDraw[] = _("THE EXCHANGE IS A DRAW");
static const u8 sResYouConcede[] = _("YOU CONCEDE THE EXCHANGE");
static const u8 sResTetzelConcedes[] = _("TETZEL CONCEDES");
static const u8 sHintMisused[] = _("Your evidence did not help your case.");
static const u8 sHintNoEvidence[] = _("Tip: cite supporting evidence.");
static const u8 sHintStronger[] = _("Tetzel's reply was stronger.");

static const u8 sTruthTitle[] = _("WHAT DID THIS DEBATE PROVE?");
static const u8 sRecordTitle[] = _("HISTORICAL RECORD");
static const u8 sClaimTitle[] = _("CLAIM ASSESSMENT");
static const u8 sClosingTitle[] = _("WINNING IS NOT TRUTH");
static const u8 sClosing1[] = _("Winning a debate does not");
static const u8 sClosing2[] = _("establish the truth of a claim.");
static const u8 sReturn[] = _("A: return to Wittenberg");

static const u8 *const sArgLabels[] = {
    sArg0,
    sArg1,
    sArg2
};

/* Colours for the debate screen. Palette 0 is the backdrop; palette 15 is
 * the text palette (index 1 white text, 10 black shadow, 0 transparent). */
static const u16 sBackdropPal[16] = {
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9)
};

static const u16 sTextPal[16] = {
    RGB(3, 4, 9), RGB(31, 31, 31), RGB(2, 2, 3), RGB(25, 25, 25),
    RGB(31, 14, 14), RGB(31, 23, 12), RGB(10, 24, 10), RGB(18, 30, 18),
    RGB(10, 14, 25), RGB(20, 24, 30), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0)
};

static const ALIGNED(4) u8 sTextColors[3] = {0, 1, 10};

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
    u8 journalReturn;
    u8 journalCount;
    u8 pageIdx;
    u8 pageCount;
    u8 pagesAfter;
    u8 argCount;
    u8 evCount;
    u8 argIndices[RF_MAX_ARGS];
    u8 evIndices[RF_MAX_EVIDENCE + 1];
    u8 journalIndices[RF_MAX_EVIDENCE];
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

/* ---------- text helpers ---------- */

static u8 *AppendNum(u8 *p, s32 value)
{
    if (value < 0) {
        p = StringAppend(p, sTxtMinus);
        value = -value;
    }
    return ConvertIntToDecimalStringN(p, value, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static u8 *AppendLine(u8 *p, const u8 *line)
{
    p = StringAppend(p, line);
    p = StringAppend(p, sTxtNL);
    return p;
}

static u8 *AppendUses(u8 *p, s32 uses)
{
    p = AppendNum(p, uses);
    return StringAppend(p, uses == 1 ? sTxtUse : sTxtUses);
}

/* Advance in pixels for one glyph in FONT_NORMAL. Letter spacing is not
 * added by the renderer for Latin text. */
static s32 CharPx(u8 c)
{
    u8 b[2];

    b[0] = c;
    b[1] = EOS;
    return GetStringWidth(FONT_NORMAL, b, 0);
}

/*
 * The text printer does not wrap lines by itself (message boxes in FireRed
 * carry explicit line breaks), so wrap at word boundaries here. Existing
 * CHAR_NEWLINE characters are kept as forced breaks. Returns the line count.
 */
static u8 WrapText(const u8 *text, u8 *out)
{
    const u8 *s = text;
    u8 *o = out;
    s32 lineW = 0;
    u8 lines = 1;

    while (*s != EOS && o < out + RF_WRAP_LEN - 4) {
        if (*s == CHAR_NEWLINE || *s == CHAR_SPACE) {
            if (*s == CHAR_NEWLINE) {
                lineW = 0;
                lines++;
            }
            else {
                lineW += CharPx(*s);
            }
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
                lines++;
            }
            while (s < w) {
                lineW += CharPx(*s);
                *o++ = *s++;
            }
        }
    }
    *o = EOS;
    return lines;
}

static void DrawText(const u8 *text)
{
    WrapText(text, sUi.wrap);
    FillWindowPixelBuffer(WIN_TEXT, PIXEL_FILL(0));
    AddTextPrinterParameterized4(WIN_TEXT, FONT_NORMAL, 8, 4, 0, 3, sTextColors, 0, sUi.wrap);
    PutWindowTilemap(WIN_TEXT);
    CopyWindowToVram(WIN_TEXT, COPYWIN_FULL);
}

/* ---------- page helpers ---------- */

static u8 *NewPage(void)
{
    u8 *page;

    if (sUi.pageCount >= RF_MAX_PAGES)
        page = sUi.pages[RF_MAX_PAGES - 1];
    else
        page = sUi.pages[sUi.pageCount++];
    *page = EOS;
    return page;
}

/*
 * Add pages with a header, a blank line, up to RF_BODY_LINES wrapped body
 * lines, a blank line and a footer. That is at most nine lines per page:
 * header, blank, five body lines, blank, footer.
 */
static void AddSectionPages(const u8 *header, const u8 *body, const u8 *footer)
{
    u8 total = WrapText(body, sUi.wrap);
    const u8 *src = sUi.wrap;
    u8 remaining = total;

    while (remaining > 0) {
        u8 *p = NewPage();
        u8 take = (remaining > RF_BODY_LINES) ? RF_BODY_LINES : remaining;
        u8 i;

        p = AppendLine(p, header);
        p = AppendLine(p, sTxtEmpty);
        for (i = 0; i < take; i++) {
            while (*src != EOS && *src != CHAR_NEWLINE)
                *p++ = *src++;
            if (*src == CHAR_NEWLINE)
                src++;
            *p++ = CHAR_NEWLINE;
        }
        *p = EOS;
        remaining -= take;
        p = AppendLine(p, sTxtEmpty);
        p = AppendLine(p, footer);
        *p = EOS;
    }
}

/* ---------- data helpers ---------- */

static const u8 *EvidenceShortName(u8 index)
{
    switch (index) {
    case RF_EV_95_THESES:
        return sEv95;
    case RF_EV_ALBRECHT_INSTRUCTION:
        return sEvInstr;
    case RF_EV_MATTHEW_4_17:
        return sEvMatt;
    default:
        return sTxtEmpty;
    }
}

static const u8 *ReliabilityName(u8 reliability)
{
    switch (reliability) {
    case RF_RELIABILITY_CONTESTED:
        return sRelContested;
    case RF_RELIABILITY_WEAK:
        return sRelWeak;
    default:
        return sRelFirm;
    }
}

static bool32 EvidenceSupports(u8 evIndex, u8 argIndex)
{
    const RfEvidence *e = &sUi.config.evidence[evIndex];
    const RfArgument *a = &sUi.config.player_args[argIndex];

    return (e->supports_mask & RF_CAT_BIT(a->category)) != 0;
}

/* Two lines: the scores of Luther and Tetzel. */
static u8 *AppendStanding(u8 *p)
{
    const RfDebate *d = &sUi.debate;

    p = StringAppend(p, sTxtLuther);
    p = StringAppend(p, sTxtCred);
    p = AppendNum(p, d->side[RF_SIDE_PLAYER].credibility);
    p = StringAppend(p, sTxtComp);
    p = AppendNum(p, d->side[RF_SIDE_PLAYER].composure);
    p = StringAppend(p, sTxtNL);
    p = StringAppend(p, sTxtTetzel);
    p = StringAppend(p, sTxtCred);
    p = AppendNum(p, d->side[RF_SIDE_OPPONENT].credibility);
    p = StringAppend(p, sTxtComp);
    p = AppendNum(p, d->side[RF_SIDE_OPPONENT].composure);
    p = StringAppend(p, sTxtNL);
    return p;
}

/* ---------- intro pages ---------- */

static void BuildIntroPages(void)
{
    u8 *p;

    sUi.pageCount = 0;

    p = NewPage();
    p = AppendLine(p, sIntroTitle);
    p = AppendLine(p, sIntroYear);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sIntroVersus);
    p = AppendLine(p, sIntroTopic);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sANext);
    *p = EOS;

    p = NewPage();
    p = AppendLine(p, sHowToWin);
    p = AppendLine(p, sHow1);
    p = AppendLine(p, sHow2);
    p = AppendLine(p, sHow3);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sHow4);
    p = AppendLine(p, sHow5);
    p = AppendNum(p, sUi.config.max_exchanges);
    p = StringAppend(p, sHow6);
    p = StringAppend(p, sTxtNL);
    p = AppendLine(p, sANextBack);
    *p = EOS;

    p = NewPage();
    p = AppendLine(p, sYourScores);
    p = AppendLine(p, sScore1);
    p = AppendLine(p, sScore2);
    p = AppendLine(p, sScore3);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sScore4);
    p = AppendLine(p, sABeginBack);
    *p = EOS;
}

/* ---------- argument menu ---------- */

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

    *p = EOS;
    p = AppendStanding(p);
    p = StringAppend(p, sTxtExchange);
    p = AppendNum(p, sUi.debate.exchange + 1);
    p = StringAppend(p, sTxtOf);
    p = AppendNum(p, sUi.config.max_exchanges);
    p = StringAppend(p, sTxtYourTurn);
    p = StringAppend(p, sTxtNL);
    p = AppendLine(p, sTxtEmpty);
    if (sUi.argCount == 0) {
        p = AppendLine(p, sTxtNoArgs);
        p = AppendLine(p, sTxtEmpty);
        p = AppendLine(p, sTxtAYield);
    } else {
        p = AppendLine(p, sTxtChooseArg);
        for (i = 0; i < sUi.argCount; i++) {
            u8 ai = sUi.argIndices[i];

            p = StringAppend(p, i == sUi.menuSel ? sTxtCursor : sTxtIndent);
            p = StringAppend(p, sArgLabels[ai]);
            p = StringAppend(p, sTxtOpenParen);
            p = AppendUses(p, sUi.debate.side[RF_SIDE_PLAYER].arg_uses[ai]);
            p = StringAppend(p, sTxtCloseParen);
            p = StringAppend(p, sTxtNL);
        }
        p = AppendLine(p, sTxtMenuFoot);
    }
    *p = EOS;
    DrawText(sUi.buf);
}

static void EnterMenu(void)
{
    sUi.state = UI_MENU;
    BuildArgList();
    DrawMenu();
}

/* ---------- evidence menu ---------- */

static void BuildEvList(void)
{
    u8 i;
    u8 n = 0;
    u8 argIndex = sUi.argIndices[sUi.menuSel];
    s32 bestStrength = -1;
    u8 bestPos = 0;

    sUi.evIndices[n++] = RF_NO_EVIDENCE;
    for (i = 0; i < sUi.config.evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (rf_debate_evidence_left(&sUi.debate, i) > 0)
            sUi.evIndices[n++] = i;
    }
    sUi.evCount = n;

    /* Pre-select the strongest evidence that supports the argument. */
    for (i = 1; i < n; i++) {
        u8 ei = sUi.evIndices[i];

        if (EvidenceSupports(ei, argIndex) && sUi.config.evidence[ei].strength > bestStrength) {
            bestStrength = sUi.config.evidence[ei].strength;
            bestPos = i;
        }
    }
    sUi.evSel = bestPos;
}

static void DrawEvidenceMenu(void)
{
    u8 *p = sUi.buf;
    u8 i;
    u8 argIndex = sUi.argIndices[sUi.menuSel];

    *p = EOS;
    p = AppendLine(p, sTxtCiteFor);
    p = AppendLine(p, sArgLabels[argIndex]);
    p = AppendLine(p, sTxtEmpty);
    for (i = 0; i < sUi.evCount; i++) {
        u8 ei = sUi.evIndices[i];

        p = StringAppend(p, i == sUi.evSel ? sTxtCursor : sTxtIndent);
        if (ei == RF_NO_EVIDENCE) {
            p = StringAppend(p, sTxtNoEvidence);
        } else {
            p = StringAppend(p, EvidenceShortName(ei));
            p = StringAppend(p, sTxtOpenParen);
            p = AppendUses(p, rf_debate_evidence_left(&sUi.debate, ei));
            p = StringAppend(p, sTxtCloseParen);
            p = StringAppend(p, EvidenceSupports(ei, argIndex) ? sTxtSupports : sTxtNoSupport);
        }
        p = StringAppend(p, sTxtNL);
    }
    p = AppendLine(p, sTxtEvidenceFoot);
    *p = EOS;
    DrawText(sUi.buf);
}

static void DrawWarning(void)
{
    u8 *p = sUi.buf;

    *p = EOS;
    p = AppendLine(p, sTxtUnsupportedHead);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sTxtUnsupported1);
    p = AppendLine(p, sTxtUnsupported2);
    p = AppendLine(p, sTxtUnsupported3);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sTxtWarnFoot);
    *p = EOS;
    DrawText(sUi.buf);
}

/* ---------- evidence journal ---------- */

static void BuildJournalList(void)
{
    u8 i;
    u8 n = 0;

    for (i = 0; i < sUi.config.evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (sUi.config.collected_evidence & (u16)(1u << i))
            sUi.journalIndices[n++] = i;
    }
    sUi.journalCount = n;
}

static void DrawJournal(void)
{
    const RfEvidence *e;
    u8 *p = sUi.buf;

    *p = EOS;
    if (sUi.journalCount == 0) {
        p = AppendLine(p, sTxtEvidenceJournal);
        p = AppendLine(p, sTxtEmpty);
        p = AppendLine(p, sTxtJournalEmpty);
        p = AppendLine(p, sTxtEmpty);
        p = AppendLine(p, sTxtBack);
        *p = EOS;
        DrawText(sUi.buf);
        return;
    }

    e = &sUi.config.evidence[sUi.journalIndices[sUi.journalIdx]];
    if (sUi.journalSub == 0) {
        p = StringAppend(p, sTxtEvidence);
        p = AppendNum(p, sUi.journalIdx + 1);
        p = StringAppend(p, sTxtOf);
        p = AppendNum(p, sUi.journalCount);
        p = StringAppend(p, sTxtNL);
        p = AppendLine(p, (const u8 *)e->title);
        p = StringAppend(p, (const u8 *)e->author);
        p = StringAppend(p, sTxtComma);
        p = StringAppend(p, (const u8 *)e->date);
        p = StringAppend(p, sTxtNL);
        p = AppendLine(p, (const u8 *)e->game_text);
        p = AppendLine(p, sTxtASource);
    } else {
        p = AppendLine(p, sTxtSource);
        p = AppendLine(p, (const u8 *)e->title);
        p = StringAppend(p, sTxtReliability);
        p = AppendLine(p, ReliabilityName(e->reliability));
        p = AppendLine(p, (const u8 *)e->citation);
        p = AppendLine(p, sTxtAExcerpt);
    }
    *p = EOS;
    DrawText(sUi.buf);
}

/* ---------- exchange pages ---------- */

static const u8 *ResultHeader(const RfExchange *r)
{
    if (r->result == RF_EXCHANGE_CONCESSION)
        return (r->actor == RF_SIDE_PLAYER) ? sResYouConcede : sResTetzelConcedes;
    if (r->result == RF_EXCHANGE_DRAWN)
        return sResDraw;
    if (r->actor == RF_SIDE_PLAYER)
        return (r->result == RF_EXCHANGE_WON) ? sResYouWin : sResYouLose;
    return (r->result == RF_EXCHANGE_WON) ? sResTetzelWins : sResTetzelLoses;
}

static const u8 *ResultHint(const RfExchange *r)
{
    if (r->actor != RF_SIDE_PLAYER || r->result != RF_EXCHANGE_LOST)
        return NULL;
    if (r->evidence_misused)
        return sHintMisused;
    if (r->evidence_index < 0)
        return sHintNoEvidence;
    return sHintStronger;
}

static void BuildResultPage(u8 *page, const RfExchange *r)
{
    const u8 *hint = ResultHint(r);
    u8 *p = page;

    p = AppendLine(p, ResultHeader(r));
    p = AppendLine(p, sTxtEmpty);
    p = AppendStanding(p);
    if (hint != NULL) {
        p = AppendLine(p, sTxtEmpty);
        p = AppendLine(p, hint);
    }
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sTxtAContinue);
    *p = EOS;
}

static void BuildExchangePages(void)
{
    const RfExchange *r = &sUi.debate.last;
    u8 *p;

    sUi.pageCount = 0;

    if (r->result == RF_EXCHANGE_CONCESSION) {
        const u8 *line = (r->actor == RF_SIDE_PLAYER) ? sTxtPlayerConcede : sTxtTetzelConcede;

        AddSectionPages((r->actor == RF_SIDE_PLAYER) ? sTxtLuther : sTxtTetzel, line, sTxtAContinue);
    } else {
        const RfArgument *arg = (r->actor == RF_SIDE_PLAYER)
            ? &sUi.config.player_args[r->arg_index]
            : &sUi.config.opp_args[r->arg_index];

        p = StringCopy(sUi.buf, (const u8 *)arg->text);
        if (r->evidence_index >= 0) {
            p = StringAppend(p, sTxtOpenParen);
            p = StringAppend(p, sTxtCited);
            p = StringAppend(p, EvidenceShortName((u8)r->evidence_index));
            p = StringAppend(p, sTxtCloseParen);
        }
        AddSectionPages((r->actor == RF_SIDE_PLAYER) ? sTxtLuther : sTxtTetzel, sUi.buf, sTxtAContinue);

        if (r->counter_index != 0xFF) {
            const RfCounter *k = &sUi.config.counters[r->counter_index];

            p = StringCopy(sUi.buf, (const u8 *)k->text);
            if (r->evidence_misused) {
                p = StringAppend(p, sTxtSpace);
                p = StringAppend(p, sTxtMisused);
            } else if (r->evidence_reduced) {
                p = StringAppend(p, sTxtSpace);
                p = StringAppend(p, sTxtReduced);
            }
            AddSectionPages((r->actor == RF_SIDE_PLAYER) ? sTxtTetzelReplies : sTxtLutherAnswers, sUi.buf, sTxtAContinue);
        }
    }

    if (sUi.pageCount < RF_MAX_PAGES) {
        u8 *page = sUi.pages[sUi.pageCount++];

        *page = EOS;
        BuildResultPage(page, r);
    }
}

static void ShowExchangePages(void)
{
    BuildExchangePages();
    sUi.pagesAfter = RF_AFTER_EXCHANGE;
    sUi.pageIdx = 0;
    sUi.state = UI_PAGES;
    DrawText(sUi.pages[0]);
}

/* ---------- truth panel pages ---------- */

static void BuildTruthPages(void)
{
    const RfTruthPanel *t = sUi.debate.config->truth;
    u8 *p;

    sUi.pageCount = 0;
    AddSectionPages(sTruthTitle, (const u8 *)rf_debate_result_line(&sUi.debate), sTxtAContinue);
    AddSectionPages(sRecordTitle, (const u8 *)t->historical_record, sTxtAContinue);
    AddSectionPages(sClaimTitle, (const u8 *)t->claim_assessment, sTxtAContinue);

    p = NewPage();
    p = AppendLine(p, sClosingTitle);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sClosing1);
    p = AppendLine(p, sClosing2);
    p = AppendLine(p, sTxtEmpty);
    p = AppendLine(p, sReturn);
    *p = EOS;
}

static void ShowTruthPages(void)
{
    BuildTruthPages();
    sUi.pagesAfter = RF_AFTER_EXIT;
    sUi.pageIdx = 0;
    sUi.state = UI_PAGES;
    DrawText(sUi.pages[0]);
}

static void ShowIntroPages(void)
{
    BuildIntroPages();
    sUi.pagesAfter = RF_AFTER_INTRO;
    sUi.pageIdx = 0;
    sUi.state = UI_PAGES;
    DrawText(sUi.pages[0]);
}

/* ---------- flow ---------- */

static void AfterExchange(void);

static void AfterPages(void)
{
    if (sUi.pagesAfter == RF_AFTER_EXIT) {
        sUi.state = UI_EXIT;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    } else {
        AfterExchange();
    }
}

static void AfterExchange(void)
{
    if (sUi.debate.outcome != RF_OUTCOME_ONGOING) {
        ShowTruthPages();
    } else if (rf_debate_active(&sUi.debate) == RF_SIDE_PLAYER) {
        EnterMenu();
    } else {
        rf_debate_opponent_act(&sUi.debate);
        PlaySE(SE_SELECT);
        ShowExchangePages();
    }
}

static void SpeakSelected(s8 ev)
{
    if (rf_debate_player_act(&sUi.debate, sUi.argIndices[sUi.menuSel], ev))
        ShowExchangePages();
    else
        EnterMenu();
}

static void OpenJournal(u8 returnState)
{
    PlaySE(SE_SELECT);
    BuildJournalList();
    sUi.journalReturn = returnState;
    sUi.journalIdx = 0;
    sUi.journalSub = 0;
    sUi.state = UI_JOURNAL;
    DrawJournal();
}

static void ReturnFromJournal(void)
{
    if (sUi.journalReturn == UI_EVIDENCE) {
        sUi.state = UI_EVIDENCE;
        DrawEvidenceMenu();
    } else {
        EnterMenu();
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
    LoadPalette(sTextPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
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
        ShowIntroPages();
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
        break;
    case UI_MENU:
        if (sUi.argCount == 0) {
            if (JOY_NEW(A_BUTTON)) {
                PlaySE(SE_SELECT);
                if (rf_debate_player_concede(&sUi.debate))
                    ShowExchangePages();
                else
                    AfterExchange();
            }
            break;
        }
        if (JOY_NEW(DPAD_UP)) {
            PlaySE(SE_SELECT);
            sUi.menuSel = (sUi.menuSel == 0) ? sUi.argCount - 1 : sUi.menuSel - 1;
            DrawMenu();
        } else if (JOY_NEW(DPAD_DOWN)) {
            PlaySE(SE_SELECT);
            sUi.menuSel = (sUi.menuSel + 1) % sUi.argCount;
            DrawMenu();
        } else if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            BuildEvList();
            sUi.state = UI_EVIDENCE;
            DrawEvidenceMenu();
        } else if (JOY_NEW(START_BUTTON)) {
            OpenJournal(UI_MENU);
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
            u8 ai = sUi.argIndices[sUi.menuSel];

            PlaySE(SE_SELECT);
            if (ei != RF_NO_EVIDENCE && !EvidenceSupports(ei, ai)) {
                sUi.state = UI_WARN;
                DrawWarning();
            } else {
                SpeakSelected((ei == RF_NO_EVIDENCE) ? -1 : (s8)ei);
            }
        } else if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            EnterMenu();
        } else if (JOY_NEW(START_BUTTON)) {
            OpenJournal(UI_EVIDENCE);
        }
        break;
    case UI_WARN:
        if (JOY_NEW(A_BUTTON)) {
            u8 ei = sUi.evIndices[sUi.evSel];

            PlaySE(SE_SELECT);
            SpeakSelected((ei == RF_NO_EVIDENCE) ? -1 : (s8)ei);
        } else if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.state = UI_EVIDENCE;
            DrawEvidenceMenu();
        }
        break;
    case UI_JOURNAL:
        if (sUi.journalCount == 0) {
            if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON) || JOY_NEW(START_BUTTON)) {
                PlaySE(SE_SELECT);
                ReturnFromJournal();
            }
            break;
        }
        if (JOY_NEW(DPAD_LEFT)) {
            PlaySE(SE_SELECT);
            sUi.journalIdx = (sUi.journalIdx == 0) ? sUi.journalCount - 1 : sUi.journalIdx - 1;
            sUi.journalSub = 0;
            DrawJournal();
        } else if (JOY_NEW(DPAD_RIGHT)) {
            PlaySE(SE_SELECT);
            sUi.journalIdx = (sUi.journalIdx + 1) % sUi.journalCount;
            sUi.journalSub = 0;
            DrawJournal();
        } else if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.journalSub ^= 1;
            DrawJournal();
        } else if (JOY_NEW(B_BUTTON) || JOY_NEW(START_BUTTON)) {
            PlaySE(SE_SELECT);
            ReturnFromJournal();
        }
        break;
    case UI_PAGES:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.pageIdx++;
            if (sUi.pageIdx >= sUi.pageCount)
                AfterPages();
            else
                DrawText(sUi.pages[sUi.pageIdx]);
        } else if (JOY_NEW(B_BUTTON) && sUi.pagesAfter == RF_AFTER_INTRO && sUi.pageIdx > 0) {
            PlaySE(SE_SELECT);
            sUi.pageIdx--;
            DrawText(sUi.pages[sUi.pageIdx]);
        }
        break;
    case UI_EXIT:
        Task_DebateExit(taskId);
        break;
    }
}
