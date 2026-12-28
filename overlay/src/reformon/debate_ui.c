/*
 * Reformon debate screen: battle-style presentation of the debate engine.
 *
 * The screen is laid out like a FireRed battle: Tetzel's sprite and status
 * box at the top, Luther's sprite and status box at the bottom, and battle
 * message boxes at the bottom. Credibility and composure are shown as
 * HP-style bars that change after every exchange.
 *
 * Flow:
 *  - The opponent opens. Its argument plays in the message box, then the
 *    answer menu offers REBUT, CITE, DISTINGUISH and CONCEDE. The chosen
 *    answer, the crowd reaction and the meter changes play in the message box.
 *  - On Luther's turn the action menu offers ARGUE, CITE, NOTES and HELP.
 *    ARGUE picks an argument (2x2 move grid) and then optional evidence;
 *    CITE picks evidence first and then the argument it backs; NOTES opens
 *    the optional sources card; HELP shows short hints. A crowd box shows
 *    how students, townsfolk and clergy lean after every exchange.
 *  - A result message ends the debate; the UI writes VAR_RESULT and returns
 *    to the overworld, where the map script plays the short result scene.
 *  - Provenance (source class, citation, reliability) stays in the data and
 *    in the optional NOTES card. Speech carries no tags or citations.
 *
 * All graphics (backdrop, debater sprites) are generated in code; no retail
 * art is used. The UI state lives on the heap.
 */

#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "gflib.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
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
    WIN_STAT_T = 0,
    WIN_STAT_L,
    WIN_PROMPT,
    WIN_ACT,
    WIN_MSG,
    WIN_ARGS,
    WIN_EV,
    WIN_WARN,
    WIN_SOURCES,
    WIN_CROWD,
    WIN_COUNT
};

enum {
    UI_INIT = 0,
    UI_MSG,
    UI_ACT,
    UI_RESP,
    UI_ARGS,
    UI_EV,
    UI_WARN,
    UI_SOURCES,
    UI_EXIT
};

enum {
    MSG_AFTER_START_TURN = 0,
    MSG_AFTER_ENTER_ACT,
    MSG_AFTER_RESPONSE,
    MSG_AFTER_EXIT
};

enum {
    FLOW_ARG_FIRST = 0,
    FLOW_EV_FIRST,
    FLOW_DEF_CITE
};

enum {
    ACT_ARGUE = 0,
    ACT_CITE,
    ACT_NOTES,
    ACT_HELP
};

enum {
    RF_C_BG = 0,
    RF_C_WHITE = 1,
    RF_C_FILL = 2,
    RF_C_GOLD = 3,
    RF_C_BARBG = 4,
    RF_C_GREEN = 6,
    RF_C_YELLOW = 7,
    RF_C_RED = 8,
    RF_C_SHADOW = 10,
    RF_C_GREY = 12
};

#define RF_MAX_PAGES 16
#define RF_PAGE_LEN 192
#define RF_WRAP_LEN 640
#define RF_BUF_LEN 1024
#define RF_MSG_W 208
#define RF_MSG_LINES 2
#define RF_SRC_W 208
#define RF_SRC_LINES 4
#define RF_NO_ARG 0xFF
#define RF_NO_EV 0xFF
#define RF_SPRITE_NONE 0xFF
#define RF_ART_W 64
#define RF_ART_H 64

#define RF_TILE_TAG_LUTHER 0x0A01
#define RF_PAL_TAG_LUTHER 0x0B01
#define RF_TILE_TAG_TETZEL 0x0A02
#define RF_PAL_TAG_TETZEL 0x0B02

static const u8 sTxtLuther[] = _("LUTHER");
static const u8 sTxtTetzel[] = _("TETZEL");
static const u8 sTxtCred[] = _("CRED");
static const u8 sTxtComp[] = _("COMP");
static const u8 sTxtWhat[] = _("What will\nLUTHER do?");
static const u8 sTxtActArgue[] = _("ARGUE");
static const u8 sTxtActCite[] = _("CITE");
static const u8 sTxtActNotes[] = _("NOTES");
static const u8 sTxtActHelp[] = _("HELP");
static const u8 sTxtCursor[] = _(">");
static const u8 sTxtEmpty[] = _("");
static const u8 sTxtNL[] = _("\n");
static const u8 sTxtSpace[] = _(" ");
static const u8 sTxtComma[] = _(", ");
static const u8 sTxtSlash[] = _("/");
static const u8 sTxtPlus[] = _(" +");
static const u8 sTxtMinus[] = _(" -");
static const u8 sTxtNoEvidence[] = _("No evidence");
static const u8 sTxtWarn1[] = _("That evidence does not");
static const u8 sTxtWarn2[] = _("support this argument.");
static const u8 sTxtWarn3[] = _("A: cite it    B: back");
static const u8 sTxtNotesHead[] = _("NOTES ");
static const u8 sTxtSourceHead[] = _("SOURCE ");
static const u8 sTxtFoot[] = _("A: next  B: back  L/R: item");
static const u8 sTxtRelFirm[] = _("Reliability: Firm");
static const u8 sTxtRelContested[] = _("Reliability: Contested");
static const u8 sTxtRelWeak[] = _("Reliability: Weak");
static const u8 sTxtJournalEmpty[] = _("No sources yet.");

static const u8 sTxtEv95[] = _("95 Theses");
static const u8 sTxtEvInstr[] = _("Instructio");
static const u8 sTxtEvMatt[] = _("Matt 4:17");
static const u8 sTxtEvCoin[] = _("Coin rhyme");

static const u8 sTxtPfxLutherUsed[] = _("LUTHER used ");
static const u8 sTxtPfxTetzelUsed[] = _("TETZEL used ");
static const u8 sTxtPfxLutherCited[] = _("LUTHER cites ");
static const u8 sTxtPfxTetzelColon[] = _("TETZEL: ");
static const u8 sTxtPfxLutherColon[] = _("LUTHER: ");
static const u8 sTxtExclaim[] = _("!");
static const u8 sTxtTetzelNoArg[] = _("TETZEL has no argument left!");
static const u8 sTxtLutherNoArg[] = _("LUTHER has no argument left!");
static const u8 sTxtTetzelYields[] = _("TETZEL yields the floor!");
static const u8 sTxtLutherYields[] = _("LUTHER yields the floor!");
static const u8 sTxtYouWin[] = _("LUTHER wins the room!");
static const u8 sTxtYouLose[] = _("TETZEL wins the room!");
static const u8 sTxtRoarLuther[] = _("The crowd roars for LUTHER!");
static const u8 sTxtRoarTetzel[] = _("The crowd roars for TETZEL!");
static const u8 sTxtFlatLuther[] = _("That point fell flat.");
static const u8 sTxtFlatTetzel[] = _("The crowd liked TETZEL's reply.");
static const u8 sTxtNotMoved[] = _("The crowd is not moved.");
static const u8 sTxtBadCite[] = _("That citation hurt\nLUTHER's case!");
static const u8 sTxtReducedCite[] = _("TETZEL brushed the\ncitation aside.");
static const u8 sTxtHint1[] = _("Pick an argument and back it\nwith evidence that fits.");
static const u8 sTxtHint2[] = _("When TETZEL speaks, rebut,\ncite, distinguish or concede.");
static const u8 sTxtHint3[] = _("Win by breaking TETZEL's\ncomposure or credibility.");
static const u8 sTxtActRebut[] = _("REBUT");
static const u8 sTxtActDistinguish[] = _("DISTINGUISH");
static const u8 sTxtActConcede[] = _("CONCEDE");
static const u8 sTxtCrowd[] = _("CROWD");
static const u8 sTxtDistinguish[] = _("LUTHER draws a distinction!");
static const u8 sTxtDistCrowd[] = _("The crowd hears him out.");
static const u8 sTxtNoCounter[] = _("LUTHER has no reply.");
static const u8 sTxtCredFell[] = _("'s credibility fell!");
static const u8 sTxtCompFell[] = _("'s composure fell!");
static const u8 sTxtBothFell1[] = _("'s credibility and");
static const u8 sTxtBothFell2[] = _("composure fell!");

static const ALIGNED(4) u8 sColWhite[3] = {0, RF_C_WHITE, RF_C_SHADOW};
static const ALIGNED(4) u8 sColGrey[3] = {0, RF_C_GREY, RF_C_SHADOW};
static const ALIGNED(4) u8 sColGold[3] = {0, RF_C_GOLD, RF_C_SHADOW};

/* Palette 0: hall backdrop. */
static const u16 sBgPal[16] = {
    RGB(3, 4, 9),  RGB(9, 9, 12),  RGB(12, 12, 15), RGB(5, 5, 7),
    RGB(7, 4, 2),  RGB(11, 7, 4),  RGB(2, 2, 3),    RGB(31, 24, 9),
    RGB(28, 14, 5), RGB(31, 29, 20), RGB(16, 16, 18), RGB(6, 6, 8),
    RGB(18, 3, 3), RGB(28, 6, 5),  RGB(31, 26, 10), RGB(31, 18, 5)
};

/* Palette 15: windows, text and bars. */
static const u16 sUiPal[16] = {
    RGB(3, 4, 9),   RGB(31, 31, 31), RGB(3, 4, 9),   RGB(31, 26, 10),
    RGB(9, 10, 14), RGB(12, 13, 18), RGB(8, 28, 8),   RGB(31, 28, 6),
    RGB(31, 8, 8),  RGB(10, 20, 31), RGB(0, 0, 0),   RGB(31, 16, 4),
    RGB(21, 23, 27), RGB(29, 24, 14), RGB(18, 3, 3), RGB(31, 31, 31)
};

/* Debater palettes (OBJ 4bpp, index 0 transparent). */
static const u16 sLutherPal[16] = {
    RGB(0, 0, 0),   RGB(5, 5, 6),   RGB(10, 10, 12), RGB(28, 21, 15),
    RGB(14, 9, 5),  RGB(1, 1, 2),   RGB(30, 28, 22), RGB(31, 25, 8),
    RGB(20, 14, 6), RGB(3, 3, 4),   RGB(22, 15, 10), RGB(31, 31, 28),
    RGB(15, 15, 17), RGB(24, 18, 12), RGB(8, 8, 9),  RGB(17, 17, 19)
};

static const u16 sTetzelPal[16] = {
    RGB(0, 0, 0),   RGB(30, 29, 26), RGB(21, 21, 22), RGB(28, 21, 15),
    RGB(26, 4, 4),  RGB(1, 1, 2),   RGB(4, 4, 5),    RGB(31, 25, 8),
    RGB(18, 10, 4), RGB(31, 31, 30), RGB(30, 12, 10), RGB(28, 4, 4),
    RGB(14, 14, 15), RGB(30, 26, 18), RGB(31, 29, 10), RGB(22, 17, 5)
};

static const struct OamData sOamDebater = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .matrixNum = 0,
    .x = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0
};

static const struct SpriteTemplate sTplLuther = {
    .tileTag = RF_TILE_TAG_LUTHER,
    .paletteTag = RF_PAL_TAG_LUTHER,
    .oam = &sOamDebater,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sTplTetzel = {
    .tileTag = RF_TILE_TAG_TETZEL,
    .paletteTag = RF_PAL_TAG_TETZEL,
    .oam = &sOamDebater,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

/* Window base blocks are chosen so all windows fit in the 512 tiles of
 * BG0's character block. Windows that are never shown together share blocks;
 * their tilemaps are cleared before another window reuses the region. */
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
        .priority = 3,
        .baseTile = 0,
    }
};

static const struct WindowTemplate sWindowTemplates[WIN_COUNT + 1] = {
    [WIN_STAT_T] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 15,
        .height = 6,
        .paletteNum = 15,
        .baseBlock = 0x000
    },
    [WIN_STAT_L] = {
        .bg = BG_TEXT,
        .tilemapLeft = 14,
        .tilemapTop = 8,
        .width = 15,
        .height = 6,
        .paletteNum = 15,
        .baseBlock = 0x05A
    },
    [WIN_PROMPT] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 14,
        .width = 17,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x0B4
    },
    [WIN_ACT] = {
        .bg = BG_TEXT,
        .tilemapLeft = 18,
        .tilemapTop = 14,
        .width = 12,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x109
    },
    [WIN_MSG] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 14,
        .width = 28,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x0B4
    },
    [WIN_ARGS] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 14,
        .width = 28,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x0B4
    },
    [WIN_EV] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 14,
        .width = 28,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x0B4
    },
    [WIN_WARN] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 14,
        .width = 28,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x0B4
    },
    [WIN_SOURCES] = {
        .bg = BG_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 2,
        .width = 28,
        .height = 13,
        .paletteNum = 15,
        .baseBlock = 0x080
    },
    [WIN_CROWD] = {
        .bg = BG_TEXT,
        .tilemapLeft = 17,
        .tilemapTop = 1,
        .width = 13,
        .height = 5,
        .paletteNum = 15,
        .baseBlock = 0x140
    },
    [WIN_COUNT] = DUMMY_WIN_TEMPLATE
};

typedef struct {
    u8 buf[RF_BUF_LEN];
    u8 wrap[RF_WRAP_LEN];
    u8 pages[RF_MAX_PAGES][RF_PAGE_LEN];
    u8 art[RF_ART_W * RF_ART_H];
    u8 tiles[2048];
    u8 state;
    u8 initState;
    u8 actSel;
    u8 respSel;
    u8 argSel;
    u8 evSel;
    u8 argCount;
    u8 evCount;
    u8 argIndices[RF_MAX_ARGS];
    u8 evIndices[RF_MAX_EVIDENCE];
    u8 pendingArg;
    s8 pendingEv;
    u8 flow;
    u8 warnReturn;
    u8 pageIdx;
    u8 pageCount;
    u8 msgAfter;
    u8 srcIdx;
    u8 srcCount;
    u8 srcCard;
    u8 srcPage;
    u8 srcPageCount;
    u8 srcIndices[RF_MAX_EVIDENCE];
    u8 beforeCred[2];
    u8 beforeComp[2];
    u8 shakeSide;
    u8 shakeTimer;
    u8 spriteLuther;
    u8 spriteTetzel;
    RfDebateConfig config;
    RfDebate debate;

} RfUiState;

/* The UI state and the backdrop tilemap live on the heap (EWRAM). The linker
 * script only places src/*.o(ewram_data) in EWRAM, not subdirectory objects,
 * so fixed EWRAM_DATA arrays here would overflow IWRAM. */
static RfUiState *sUiPtr;
#define sUi (*sUiPtr)
static u16 *sBackdropMap;

static void Task_Debate(u8 taskId);
static void CB2_Debate(void);
static const u8 *EvidenceShortName(u8 index);
static bool32 EvidenceSupports(u8 evIndex, u8 argIndex);
static bool32 EvidenceSupportsDefence(u8 evIndex);
static void StartTurn(void);
static void EnterAct(void);
static void EnterResponse(void);
static void DoResponse(u8 defence, s8 evIndex);
static void AfterMessages(void);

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
    FadeOutAndPlayNewMapMusic(MUS_RF_DEBATE, 8);

    block = AllocZeroed(sizeof(RfUiState) + 0x804);
    sUiPtr = (RfUiState *)block;
    sBackdropMap = (u16 *)(block + ((sizeof(RfUiState) + 3) & ~3));
    sUi.state = UI_INIT;
    sUi.initState = 0;
    sUi.spriteLuther = RF_SPRITE_NONE;
    sUi.spriteTetzel = RF_SPRITE_NONE;
    sUi.pendingArg = RF_NO_ARG;
    sUi.pendingEv = -1;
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

static s32 CharPx(u8 c)
{
    u8 b[2];

    b[0] = c;
    b[1] = EOS;
    return GetStringWidth(FONT_NORMAL, b, 0);
}

/* The text printer does not wrap lines by itself (message boxes carry
 * explicit line breaks), so wrap at word boundaries here. Existing
 * CHAR_NEWLINE characters are kept as forced breaks. Returns the line count. */
static u8 WrapText(const u8 *text, u8 *out, s32 maxW)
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
            } else {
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
            if (lineW > 0 && lineW + wW > maxW) {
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

static u8 *AppendNum(u8 *p, s32 value)
{
    if (value < 0) {
        p = StringAppend(p, sTxtMinus);
        value = -value;
    }
    return ConvertIntToDecimalStringN(p, value, STR_CONV_MODE_LEFT_ALIGN, 3);
}

static void PrintAt(u8 winId, u8 x, u8 y, const u8 *text, const u8 *colors)
{
    AddTextPrinterParameterized4(winId, FONT_NORMAL, x, y, 0, 3, colors, 0, text);
}

/* ---------- window helpers ---------- */

static void FrameWindow(u8 winId, u16 pw, u16 ph, u8 fill, u8 border)
{
    FillWindowPixelBuffer(winId, PIXEL_FILL(fill));
    FillWindowPixelRect(winId, PIXEL_FILL(border), 0, 0, pw, 1);
    FillWindowPixelRect(winId, PIXEL_FILL(border), 0, ph - 1, pw, 1);
    FillWindowPixelRect(winId, PIXEL_FILL(border), 0, 0, 1, ph);
    FillWindowPixelRect(winId, PIXEL_FILL(border), pw - 1, 0, 1, ph);
}

static void ShowWindowDone(u8 winId)
{
    PutWindowTilemap(winId);
    CopyWindowToVram(winId, COPYWIN_FULL);
}

static void ClearBottomWindows(void)
{
    ClearWindowTilemap(WIN_PROMPT);
    ClearWindowTilemap(WIN_ACT);
    ClearWindowTilemap(WIN_MSG);
    ClearWindowTilemap(WIN_ARGS);
    ClearWindowTilemap(WIN_EV);
    ClearWindowTilemap(WIN_WARN);
    CopyWindowToVram(WIN_MSG, COPYWIN_MAP);
}

/* ---------- status bars ---------- */

/* Bars fill against the side's starting value (`maxValue`), so a low
 * starting pool still shows full bars at the start of the debate. */
static void DrawBar(u8 winId, u8 y, const u8 *label, u8 value, u8 maxValue)
{
    u8 color;
    u8 *p;
    s32 w;

    if (maxValue < 1)
        maxValue = 1;
    if (value * 2 > maxValue)
        color = RF_C_GREEN;
    else if (value * 4 > maxValue)
        color = RF_C_YELLOW;
    else
        color = RF_C_RED;

    PrintAt(winId, 6, y, label, sColGrey);
    FillWindowPixelRect(winId, PIXEL_FILL(RF_C_GOLD), 40, y + 1, 52, 7);
    FillWindowPixelRect(winId, PIXEL_FILL(RF_C_BARBG), 41, y + 2, 50, 5);
    if (value > 0) {
        w = (50 * (s32)value) / (s32)maxValue;
        if (w > 50)
            w = 50;
        if (w < 1)
            w = 1;
        FillWindowPixelRect(winId, PIXEL_FILL(color), 41, y + 2, (u16)w, 5);
    }
    p = ConvertIntToDecimalStringN(sUi.buf, value, STR_CONV_MODE_LEFT_ALIGN, 3);
    *p = EOS;
    PrintAt(winId, 95, y, sUi.buf, sColWhite);
}

static void DrawStatusBox(u8 winId, const u8 *name, u8 cred, u8 comp,
                          u8 maxCred, u8 maxComp)
{
    FrameWindow(winId, 120, 48, RF_C_FILL, RF_C_GOLD);
    PrintAt(winId, 6, 1, name, sColGold);
    DrawBar(winId, 15, sTxtCred, cred, maxCred);
    DrawBar(winId, 30, sTxtComp, comp, maxComp);
    ShowWindowDone(winId);
}

/* Signed value with a leading ` +` or ` -` and no sign for zero. */
static u8 *AppendSigned(u8 *p, s32 value)
{
    if (value > 0) {
        p = StringAppend(p, sTxtPlus);
    } else if (value < 0) {
        p = StringAppend(p, sTxtMinus);
        value = -value;
    }
    return ConvertIntToDecimalStringN(p, value, STR_CONV_MODE_LEFT_ALIGN, 2);
}

/* Crowd box (top right): one line per audience group, with its disposition
 * toward Luther: +3..-3. */
static void DrawCrowdBox(void)
{
    u8 g;
    u8 line[24];

    FrameWindow(WIN_CROWD, 104, 40, RF_C_FILL, RF_C_GOLD);
    PrintAt(WIN_CROWD, 4, 1, sTxtCrowd, sColGold);
    for (g = 0; g < sUi.config.audience_count && g < RF_MAX_AUDIENCE; g++) {
        s8 v = rf_debate_audience(&sUi.debate, g);
        u8 *p = StringCopy(line, (const u8 *)sUi.config.audience[g].name);

        p = AppendSigned(p, v);
        *p = EOS;
        PrintAt(WIN_CROWD, 4, (u8)(10 + g * 9), line,
                (v > 0) ? sColWhite : sColGrey);
    }
    ShowWindowDone(WIN_CROWD);
}

static void RedrawStatus(void)
{
    DrawStatusBox(WIN_STAT_T, sTxtTetzel,
                  (u8)sUi.debate.side[RF_SIDE_OPPONENT].credibility,
                  (u8)sUi.debate.side[RF_SIDE_OPPONENT].composure,
                  (u8)sUi.config.opp_def.credibility,
                  (u8)sUi.config.opp_def.composure);
    DrawStatusBox(WIN_STAT_L, sTxtLuther,
                  (u8)sUi.debate.side[RF_SIDE_PLAYER].credibility,
                  (u8)sUi.debate.side[RF_SIDE_PLAYER].composure,
                  (u8)sUi.config.player_def.credibility,
                  (u8)sUi.config.player_def.composure);
    DrawCrowdBox();
}

/* ---------- message queue ---------- */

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

static void MsgReset(void)
{
    sUi.pageCount = 0;
}

/* Wrap a text at RF_MSG_W and split it into pages of RF_MSG_LINES lines. */
static void MsgAdd(const u8 *text)
{
    u8 total;
    s32 maxW;
    u8 linesPerPage;
    const u8 *src;
    u8 remaining;

    if (text == NULL || *text == EOS)
        return;
    maxW = RF_MSG_W;
    linesPerPage = RF_MSG_LINES;
    total = WrapText(text, sUi.wrap, maxW);
    src = sUi.wrap;
    remaining = total;
    while (remaining > 0) {
        u8 *p = NewPage();
        u8 take = (remaining > linesPerPage) ? linesPerPage : remaining;
        u8 i;

        for (i = 0; i < take; i++) {
            while (*src != EOS && *src != CHAR_NEWLINE)
                *p++ = *src++;
            if (*src == CHAR_NEWLINE)
                src++;
            if (i + 1 < take)
                *p++ = CHAR_NEWLINE;
        }
        *p = EOS;
        remaining -= take;
    }
}

static void MsgAddPrefix(const u8 *prefix, const u8 *text, const u8 *suffix)
{
    u8 *p = StringCopy(sUi.buf, prefix);

    if (text != NULL)
        p = StringAppend(p, text);
    if (suffix != NULL)
        p = StringAppend(p, suffix);
    *p = EOS;
    MsgAdd(sUi.buf);
}

static void DrawMessage(void)
{
    ClearBottomWindows();
    FrameWindow(WIN_MSG, 224, 40, RF_C_FILL, RF_C_GOLD);
    PrintAt(WIN_MSG, 8, 4, sUi.pages[sUi.pageIdx], sColWhite);
    ShowWindowDone(WIN_MSG);
}

static void MsgShow(u8 after)
{
    sUi.msgAfter = after;
    if (sUi.pageCount == 0) {
        if (after == MSG_AFTER_EXIT) {
            sUi.state = UI_EXIT;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        } else {
            AfterMessages();
        }
        return;
    }
    sUi.pageIdx = 0;
    sUi.state = UI_MSG;
    DrawMessage();
}

/* ---------- exchange text ---------- */

static void SaveStanding(void)
{
    sUi.beforeCred[RF_SIDE_PLAYER] = (u8)sUi.debate.side[RF_SIDE_PLAYER].credibility;
    sUi.beforeCred[RF_SIDE_OPPONENT] = (u8)sUi.debate.side[RF_SIDE_OPPONENT].credibility;
    sUi.beforeComp[RF_SIDE_PLAYER] = (u8)sUi.debate.side[RF_SIDE_PLAYER].composure;
    sUi.beforeComp[RF_SIDE_OPPONENT] = (u8)sUi.debate.side[RF_SIDE_OPPONENT].composure;
}

static void AddDropMsg(const u8 *who, const u8 *tail1, const u8 *tail2)
{
    u8 *p = StringCopy(sUi.buf, who);

    p = StringAppend(p, tail1);
    if (tail2 != NULL)
        p = StringAppend(p, tail2);
    *p = EOS;
    MsgAdd(sUi.buf);
}

static void AddDropLines(void)
{
    u8 side;

    for (side = 0; side < 2; side++) {
        const u8 *who = (side == RF_SIDE_PLAYER) ? sTxtLuther : sTxtTetzel;
        u8 dcred = sUi.beforeCred[side] > (u8)sUi.debate.side[side].credibility;
        u8 dcomp = sUi.beforeComp[side] > (u8)sUi.debate.side[side].composure;

        if (dcred && dcomp)
            AddDropMsg(who, sTxtBothFell1, sTxtBothFell2);
        else if (dcred)
            AddDropMsg(who, sTxtCredFell, NULL);
        else if (dcomp)
            AddDropMsg(who, sTxtCompFell, NULL);
    }
}

static void AddCrowdLine(void)
{
    const RfExchange *r = &sUi.debate.last;

    if (r->result == RF_EXCHANGE_CONCESSION) {
        MsgAdd((r->actor == RF_SIDE_PLAYER) ? sTxtLutherYields : sTxtTetzelYields);
    } else if (r->result == RF_EXCHANGE_DISTINCTION) {
        MsgAdd(sTxtDistCrowd);
    } else if (r->result == RF_EXCHANGE_DRAWN) {
        MsgAdd(sTxtNotMoved);
    } else if (r->result == RF_EXCHANGE_WON) {
        MsgAdd((r->actor == RF_SIDE_PLAYER) ? sTxtRoarLuther : sTxtRoarTetzel);
    } else {
        MsgAdd((r->actor == RF_SIDE_PLAYER) ? sTxtFlatLuther : sTxtFlatTetzel);
    }
}

static void SetShake(u8 side, u8 frames)
{
    sUi.shakeSide = (side == RF_SIDE_PLAYER) ? 1 : 2;
    sUi.shakeTimer = frames;
}

static void ShakeLoser(void)
{
    const RfExchange *r = &sUi.debate.last;

    if (r->result == RF_EXCHANGE_WON)
        SetShake((u8)(r->actor ^ 1), 12);
    else if (r->result == RF_EXCHANGE_LOST)
        SetShake(r->actor, 12);
}

static void BuildPlayerMessages(u8 argIndex, s8 evIndex)
{
    const RfExchange *r = &sUi.debate.last;
    const RfArgument *arg = &sUi.config.player_args[argIndex];

    MsgReset();
    MsgAddPrefix(sTxtPfxLutherUsed, (const u8 *)arg->name, NULL);
    MsgAdd((const u8 *)arg->text);

    if (evIndex >= 0) {
        MsgAddPrefix(sTxtPfxLutherCited, EvidenceShortName((u8)evIndex), sTxtExclaim);
        if (r->evidence_misused)
            MsgAdd(sTxtBadCite);
        else if (r->evidence_reduced)
            MsgAdd(sTxtReducedCite);
    }
    if (r->counter_index != 0xFF) {
        const RfCounter *k = &sUi.config.counters[r->counter_index];

        MsgAddPrefix(sTxtPfxTetzelColon, (const u8 *)k->text, NULL);
    }
    AddCrowdLine();
    AddDropLines();
}

/* Outcome of Luther's answer (rebut, cite, distinguish or concede) to a
 * pending Tetzel claim. */
static void BuildResponseMessages(void)
{
    const RfExchange *r = &sUi.debate.last;

    MsgReset();
    if (r->result == RF_EXCHANGE_CONCESSION) {
        MsgAdd(sTxtLutherYields);
        AddDropLines();
        return;
    }
    if (r->result == RF_EXCHANGE_DISTINCTION) {
        MsgAdd(sTxtDistinguish);
        AddCrowdLine();
        AddDropLines();
        return;
    }
    if (r->evidence_index >= 0) {
        MsgAddPrefix(sTxtPfxLutherCited, EvidenceShortName((u8)r->evidence_index), sTxtExclaim);
        if (r->evidence_misused)
            MsgAdd(sTxtBadCite);
    }
    if (r->counter_index != 0xFF) {
        const RfCounter *k = &sUi.config.counters[r->counter_index];

        MsgAddPrefix(sTxtPfxLutherColon, (const u8 *)k->text, NULL);
    } else {
        MsgAdd(sTxtNoCounter);
    }
    AddCrowdLine();
    AddDropLines();
}

static void BuildOpponentMessages(void)
{
    const RfExchange *r = &sUi.debate.last;

    MsgReset();
    if (r->result == RF_EXCHANGE_CONCESSION) {
        MsgAdd(sTxtTetzelNoArg);
        MsgAdd(sTxtTetzelYields);
        AddDropLines();
        return;
    }
    {
        const RfArgument *arg = &sUi.config.opp_args[r->arg_index];

        MsgAddPrefix(sTxtPfxTetzelUsed, (const u8 *)arg->name, NULL);
        MsgAdd((const u8 *)arg->text);
    }
    if (r->counter_index != 0xFF) {
        const RfCounter *k = &sUi.config.counters[r->counter_index];

        MsgAddPrefix(sTxtPfxLutherColon, (const u8 *)k->text, NULL);
    }
    AddCrowdLine();
    AddDropLines();
}

/* ---------- screens ---------- */

static void DrawArgGrid(void)
{
    u8 i;

    ClearBottomWindows();
    FrameWindow(WIN_ARGS, 224, 40, RF_C_FILL, RF_C_GOLD);
    for (i = 0; i < sUi.argCount; i++) {
        u8 ai = sUi.argIndices[i];
        u8 col = i & 1;
        u8 row = i >> 1;
        u8 x = (u8)(4 + col * 112);
        u8 y = (u8)(4 + row * 18);
        u8 *p;

        if (i == sUi.argSel)
            PrintAt(WIN_ARGS, x, y, sTxtCursor, sColGold);
        p = StringCopy(sUi.buf, (const u8 *)sUi.config.player_args[ai].name);
        p = StringAppend(p, sTxtSpace);
        p = AppendNum(p, sUi.debate.side[RF_SIDE_PLAYER].arg_uses[ai]);
        p = StringAppend(p, sTxtSlash);
        p = AppendNum(p, sUi.config.player_args[ai].uses);
        *p = EOS;
        PrintAt(WIN_ARGS, (u8)(x + 8), y, sUi.buf,
                (i == sUi.argSel) ? sColWhite : sColGrey);
    }
    ShowWindowDone(WIN_ARGS);
    sUi.state = UI_ARGS;
}

static void BuildArgList(void)
{
    sUi.argCount = rf_debate_available_args(&sUi.debate, RF_SIDE_PLAYER,
                                            sUi.argIndices, ARRAY_COUNT(sUi.argIndices));
    if (sUi.argSel >= sUi.argCount)
        sUi.argSel = sUi.argCount ? (u8)(sUi.argCount - 1) : 0;
}

static void DrawEvGrid(void)
{
    u8 i;
    u8 total = (u8)(sUi.evCount + 1);

    ClearBottomWindows();
    FrameWindow(WIN_EV, 224, 40, RF_C_FILL, RF_C_GOLD);
    for (i = 0; i < total; i++) {
        u8 col = i & 1;
        u8 row = i >> 1;
        u8 x = (u8)(4 + col * 112);
        u8 y = (u8)(4 + row * 18);
        u8 *p;

        if (i == sUi.evSel)
            PrintAt(WIN_EV, x, y, sTxtCursor, sColGold);
        if (i == 0) {
            p = StringCopy(sUi.buf, sTxtNoEvidence);
        } else {
            u8 ei = sUi.evIndices[i - 1];

            p = StringCopy(sUi.buf, EvidenceShortName(ei));
            p = StringAppend(p, sTxtSpace);
            p = AppendNum(p, rf_debate_evidence_left(&sUi.debate, ei));
            p = StringAppend(p, sTxtSlash);
            p = AppendNum(p, sUi.config.evidence[ei].uses);
            if (sUi.flow == FLOW_ARG_FIRST || sUi.flow == FLOW_DEF_CITE) {
                bool32 supported = (sUi.flow == FLOW_ARG_FIRST)
                    ? EvidenceSupports(ei, sUi.pendingArg)
                    : EvidenceSupportsDefence(ei);

                if (supported)
                    p = StringAppend(p, sTxtPlus);
                else
                    p = StringAppend(p, sTxtMinus);
            }
        }
        *p = EOS;
        PrintAt(WIN_EV, (u8)(x + 8), y, sUi.buf,
                (i == sUi.evSel) ? sColWhite : sColGrey);
    }
    ShowWindowDone(WIN_EV);
    sUi.state = UI_EV;
}

static void BuildEvList(void)
{
    u8 i;
    u8 n = 0;

    for (i = 0; i < sUi.config.evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (rf_debate_evidence_left(&sUi.debate, i) > 0)
            sUi.evIndices[n++] = i;
    }
    sUi.evCount = n;
    sUi.evSel = 0;
    if (sUi.flow == FLOW_ARG_FIRST) {
        s32 bestStrength = -1;
        u8 bestPos = 0;

        for (i = 0; i < n; i++) {
            u8 ei = sUi.evIndices[i];

            if (EvidenceSupports(ei, sUi.pendingArg)
                && sUi.config.evidence[ei].strength > bestStrength) {
                bestStrength = sUi.config.evidence[ei].strength;
                bestPos = (u8)(i + 1);
            }
        }
        sUi.evSel = bestPos;
    } else if (sUi.flow == FLOW_DEF_CITE) {
        s32 bestStrength = -1;
        u8 bestPos = 0;

        for (i = 0; i < n; i++) {
            u8 ei = sUi.evIndices[i];

            if (EvidenceSupportsDefence(ei)
                && sUi.config.evidence[ei].strength > bestStrength) {
                bestStrength = sUi.config.evidence[ei].strength;
                bestPos = (u8)(i + 1);
            }
        }
        sUi.evSel = bestPos;
    }
}

static void DrawActWindow(void)
{
    u8 i;
    const u8 *labels[4];

    labels[ACT_ARGUE] = sTxtActArgue;
    labels[ACT_CITE] = sTxtActCite;
    labels[ACT_NOTES] = sTxtActNotes;
    labels[ACT_HELP] = sTxtActHelp;

    FrameWindow(WIN_ACT, 96, 40, RF_C_FILL, RF_C_GOLD);
    for (i = 0; i < 4; i++) {
        u8 col = i & 1;
        u8 row = i >> 1;
        u8 x = (u8)(3 + col * 48);
        u8 y = (u8)(5 + row * 18);

        if (i == sUi.actSel)
            PrintAt(WIN_ACT, x, y, sTxtCursor, sColGold);
        PrintAt(WIN_ACT, (u8)(x + 8), y, labels[i],
                (i == sUi.actSel) ? sColWhite : sColGrey);
    }
    ShowWindowDone(WIN_ACT);
}

static void DrawPrompt(void)
{
    FrameWindow(WIN_PROMPT, 136, 40, RF_C_FILL, RF_C_GOLD);
    PrintAt(WIN_PROMPT, 10, 4, sTxtWhat, sColWhite);
    ShowWindowDone(WIN_PROMPT);
}

static void EnterAct(void)
{
    ClearBottomWindows();
    DrawPrompt();
    DrawActWindow();
    sUi.state = UI_ACT;
}

static void DrawRespWindow(void)
{
    const u8 *labels[4];
    u8 i;

    labels[0] = sTxtActRebut;
    labels[1] = sTxtActCite;
    labels[2] = sTxtActDistinguish;
    labels[3] = sTxtActConcede;
    ClearBottomWindows();
    FrameWindow(WIN_ARGS, 224, 40, RF_C_FILL, RF_C_GOLD);
    for (i = 0; i < 4; i++) {
        u8 col = i & 1;
        u8 row = i >> 1;
        u8 x = (u8)(4 + col * 112);
        u8 y = (u8)(4 + row * 18);

        if (i == sUi.respSel)
            PrintAt(WIN_ARGS, x, y, sTxtCursor, sColGold);
        PrintAt(WIN_ARGS, (u8)(x + 8), y, labels[i],
                (i == sUi.respSel) ? sColWhite : sColGrey);
    }
    ShowWindowDone(WIN_ARGS);
    sUi.state = UI_RESP;
}

static void EnterResponse(void)
{
    sUi.respSel = 0;
    DrawRespWindow();
}

static void QueueResult(void)
{
    MsgReset();
    if (sUi.debate.outcome == RF_OUTCOME_VICTORY) {
        MsgAdd(sTxtTetzelYields);
        MsgAdd(sTxtYouWin);
    } else {
        MsgAdd(sTxtLutherYields);
        MsgAdd(sTxtYouLose);
    }
}

static void DoPlayerAutoYield(void)
{
    MsgReset();
    SaveStanding();
    if (!rf_debate_player_concede(&sUi.debate)) {
        EnterAct();
        return;
    }
    MsgAdd(sTxtLutherNoArg);
    MsgAdd(sTxtLutherYields);
    AddDropLines();
    RedrawStatus();
    MsgShow(MSG_AFTER_START_TURN);
}

static void DoOpponentTurn(void)
{
    SaveStanding();
    if (!rf_debate_opponent_act(&sUi.debate)) {
        StartTurn();
        return;
    }
    if (rf_debate_pending(&sUi.debate)) {
        const RfArgument *arg = &sUi.config.opp_args[sUi.debate.pending_arg];

        /* Tetzel speaks; Luther answers on the response menu. */
        MsgReset();
        MsgAddPrefix(sTxtPfxTetzelUsed, (const u8 *)arg->name, NULL);
        MsgAdd((const u8 *)arg->text);
        MsgShow(MSG_AFTER_RESPONSE);
        return;
    }
    /* Tetzel had no argument left and yielded. */
    BuildOpponentMessages();
    ShakeLoser();
    RedrawStatus();
    MsgShow(MSG_AFTER_START_TURN);
}

static void StartTurn(void)
{
    if (sUi.debate.outcome != RF_OUTCOME_ONGOING) {
        QueueResult();
        MsgShow(MSG_AFTER_EXIT);
        return;
    }
    if (rf_debate_pending(&sUi.debate)) {
        EnterResponse();
        return;
    }
    if (rf_debate_active(&sUi.debate) == RF_SIDE_PLAYER) {
        BuildArgList();
        if (sUi.argCount == 0) {
            DoPlayerAutoYield();
            return;
        }
        EnterAct();
    } else {
        DoOpponentTurn();
    }
}

static void SpeakSelected(u8 argIndex, s8 evIndex)
{
    SaveStanding();
    if (!rf_debate_player_act(&sUi.debate, argIndex, evIndex)) {
        EnterAct();
        return;
    }
    BuildPlayerMessages(argIndex, evIndex);
    ShakeLoser();
    RedrawStatus();
    MsgShow(MSG_AFTER_START_TURN);
}

/* Apply Luther's answer to Tetzel's pending claim and show the result. */
static void DoResponse(u8 defence, s8 evIndex)
{
    u8 ok;

    SaveStanding();
    switch (defence) {
    case RF_DEFENCE_REBUT:
        ok = rf_debate_player_rebut(&sUi.debate);
        break;
    case RF_DEFENCE_CITE:
        ok = (evIndex >= 0)
            ? rf_debate_player_cite(&sUi.debate, evIndex)
            : rf_debate_player_rebut(&sUi.debate);
        break;
    case RF_DEFENCE_DISTINGUISH:
        ok = rf_debate_player_distinguish(&sUi.debate);
        break;
    default:
        ok = rf_debate_player_concede(&sUi.debate);
        break;
    }
    if (!ok) {
        EnterResponse();
        return;
    }
    BuildResponseMessages();
    ShakeLoser();
    RedrawStatus();
    MsgShow(MSG_AFTER_START_TURN);
}

static void AfterMessages(void)
{
    if (sUi.msgAfter == MSG_AFTER_EXIT) {
        sUi.state = UI_EXIT;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        return;
    }
    if (sUi.msgAfter == MSG_AFTER_RESPONSE) {
        EnterResponse();
        return;
    }
    if (sUi.msgAfter == MSG_AFTER_ENTER_ACT) {
        EnterAct();
        return;
    }
    StartTurn();
}

/* ---------- sources card ---------- */

static const u8 *EvidenceShortName(u8 index)
{
    switch (index) {
    case RF_EV_95_THESES:
        return sTxtEv95;
    case RF_EV_ALBRECHT_INSTRUCTION:
        return sTxtEvInstr;
    case RF_EV_MATTHEW_4_17:
        return sTxtEvMatt;
    case RF_EV_COIN_RHYME:
        return sTxtEvCoin;
    default:
        return sTxtEmpty;
    }
}

static const u8 *ReliabilityName(u8 reliability)
{
    switch (reliability) {
    case RF_RELIABILITY_CONTESTED:
        return sTxtRelContested;
    case RF_RELIABILITY_WEAK:
        return sTxtRelWeak;
    default:
        return sTxtRelFirm;
    }
}

static bool32 EvidenceSupports(u8 evIndex, u8 argIndex)
{
    const RfEvidence *e = &sUi.config.evidence[evIndex];
    const RfArgument *a = &sUi.config.player_args[argIndex];

    return (e->supports_mask & RF_CAT_BIT(a->category)) != 0;
}

/* The player counter the engine will use against Tetzel's pending claim:
 * the strongest answering player counter, or the strongest player counter
 * when none answers. */
static const RfCounter *AnsweringCounter(u8 oppArgIndex)
{
    const RfArgument *arg = &sUi.config.opp_args[oppArgIndex];
    const RfCounter *best = NULL;
    u8 bestStrength = 0;
    u8 i;

    for (i = 0; i < sUi.config.counter_count && i < RF_MAX_COUNTERS; i++) {
        const RfCounter *c = &sUi.config.counters[i];

        if (c->side != RF_SIDE_PLAYER)
            continue;
        if ((c->answers_categories & RF_CAT_BIT(arg->category)) == 0
            && (c->answers_tags & arg->tags) == 0)
            continue;
        if (best == NULL || c->strength > bestStrength) {
            best = c;
            bestStrength = c->strength;
        }
    }
    if (best != NULL)
        return best;
    for (i = 0; i < sUi.config.counter_count && i < RF_MAX_COUNTERS; i++) {
        const RfCounter *c = &sUi.config.counters[i];

        if (c->side != RF_SIDE_PLAYER)
            continue;
        if (best == NULL || c->strength > bestStrength) {
            best = c;
            bestStrength = c->strength;
        }
    }
    return best;
}

/* Evidence helps a CITE answer only when it supports the category of the
 * player counter that answers Tetzel's pending claim. */
static bool32 EvidenceSupportsDefence(u8 evIndex)
{
    const RfCounter *counter = AnsweringCounter(sUi.debate.pending_arg);
    const RfEvidence *e = &sUi.config.evidence[evIndex];

    return counter != NULL && (e->supports_mask & RF_CAT_BIT(counter->category)) != 0;
}

static void AddCardPages(const u8 *header, const u8 *body)
{
    u8 total = WrapText(body, sUi.wrap, RF_SRC_W);
    const u8 *src = sUi.wrap;
    u8 remaining = total;

    while (remaining > 0) {
        u8 *p = NewPage();
        u8 take = (remaining > RF_SRC_LINES) ? RF_SRC_LINES : remaining;
        u8 i;

        p = StringAppend(p, header);
        *p++ = CHAR_NEWLINE;
        for (i = 0; i < take; i++) {
            while (*src != EOS && *src != CHAR_NEWLINE)
                *p++ = *src++;
            if (*src == CHAR_NEWLINE)
                src++;
            if (i + 1 < take)
                *p++ = CHAR_NEWLINE;
        }
        *p = EOS;
        remaining -= take;
    }
}

static void BuildSourcePages(void)
{
    const RfEvidence *e = &sUi.config.evidence[sUi.srcIndices[sUi.srcIdx]];
    u8 *p;

    sUi.pageCount = 0;
    p = StringCopy(sUi.buf, (sUi.srcCard == 0) ? sTxtNotesHead : sTxtSourceHead);
    p = AppendNum(p, sUi.srcIdx + 1);
    p = StringAppend(p, sTxtSlash);
    p = AppendNum(p, sUi.srcCount);
    *p = EOS;

    if (sUi.srcCard == 0) {
        u8 *body;

        body = StringCopy(sUi.buf + 40, (const u8 *)e->title);
        body = StringAppend(body, sTxtComma);
        body = StringAppend(body, (const u8 *)e->author);
        body = StringAppend(body, sTxtComma);
        body = StringAppend(body, (const u8 *)e->date);
        body = StringAppend(body, sTxtNL);
        body = StringAppend(body, (const u8 *)e->game_text);
        *body = EOS;
        AddCardPages(sUi.buf, sUi.buf + 40);
    } else {
        u8 *body;

        body = StringCopy(sUi.buf + 40, ReliabilityName(e->reliability));
        body = StringAppend(body, sTxtNL);
        body = StringAppend(body, (const u8 *)e->citation);
        *body = EOS;
        AddCardPages(sUi.buf, sUi.buf + 40);
    }
    sUi.srcPage = 0;
    sUi.srcPageCount = sUi.pageCount;
}

static void DrawSourcePage(void)
{
    FrameWindow(WIN_SOURCES, 224, 104, RF_C_FILL, RF_C_GOLD);
    if (sUi.srcCount == 0) {
        PrintAt(WIN_SOURCES, 8, 20, sTxtJournalEmpty, sColWhite);
    } else {
        PrintAt(WIN_SOURCES, 8, 2, sUi.pages[sUi.srcPage], sColWhite);
        PrintAt(WIN_SOURCES, 8, 88, sTxtFoot, sColGrey);
    }
    ShowWindowDone(WIN_SOURCES);
}

static void OpenSources(void)
{
    u8 i;
    u8 n = 0;

    for (i = 0; i < sUi.config.evidence_count && i < RF_MAX_EVIDENCE; i++) {
        if (sUi.config.collected_evidence & (u16)(1u << i))
            sUi.srcIndices[n++] = i;
    }
    sUi.srcCount = n;
    sUi.srcIdx = 0;
    sUi.srcCard = 0;
    if (n > 0)
        BuildSourcePages();
    else
        sUi.srcPageCount = 0;
    if (sUi.spriteLuther != RF_SPRITE_NONE)
        gSprites[sUi.spriteLuther].invisible = TRUE;
    if (sUi.spriteTetzel != RF_SPRITE_NONE)
        gSprites[sUi.spriteTetzel].invisible = TRUE;
    ClearWindowTilemap(WIN_STAT_T);
    ClearWindowTilemap(WIN_STAT_L);
    ClearWindowTilemap(WIN_CROWD);
    ClearBottomWindows();
    sUi.state = UI_SOURCES;
    DrawSourcePage();
}

static void CloseSources(void)
{
    ClearWindowTilemap(WIN_SOURCES);
    CopyWindowToVram(WIN_SOURCES, COPYWIN_MAP);
    if (sUi.spriteLuther != RF_SPRITE_NONE)
        gSprites[sUi.spriteLuther].invisible = FALSE;
    if (sUi.spriteTetzel != RF_SPRITE_NONE)
        gSprites[sUi.spriteTetzel].invisible = FALSE;
    RedrawStatus();
    EnterAct();
}

/* ---------- backdrop and sprite art ---------- */

static u8 BgPixelAt(s32 x, s32 y)
{
    s32 cx;
    s32 dx;
    s32 half;
    s32 row;
    s32 off;

    if (y >= 104) {
        row = (y - 104) / 14;
        off = (row & 1) ? 12 : 0;
        if ((y - 104) % 14 == 0)
            return 3;
        if ((x + off) % 36 == 0)
            return 3;
        if (y < 107)
            return 5;
        if ((x + off) % 36 < 2)
            return 5;
        return ((x * 3 + y * 5) & 15) == 0 ? 5 : 4;
    }
    if (x < 12 || x >= 228) {
        if (x == 0 || x == 239)
            return 11;
        return ((x & 3) == 0) ? 11 : 10;
    }
    /* two wall torches */
    if ((x >= 74 && x <= 82 && y >= 34 && y <= 52)
        || (x >= 158 && x <= 166 && y >= 34 && y <= 52)) {
        s32 tx = (x <= 82) ? 78 : 162;
        s32 ddx = x - tx;
        s32 ddy = y - 38;

        if (ddx * ddx * 25 + ddy * ddy * 9 <= 9 * 25) {
            if (ddx * ddx * 4 + (y - 40) * (y - 40) <= 9)
                return 7;
            return 15;
        }
        if (y >= 44 && y <= 49 && x >= tx - 1 && x <= tx + 1)
            return 6;
        if (y >= 50 && y <= 52 && x >= tx - 3 && x <= tx + 3)
            return 6;
    }
    /* central pointed window */
    cx = 120;
    if (x >= 88 && x <= 151 && y >= 8 && y <= 76) {
        if (y < 34)
            half = ((y - 8) * 28) / 26;
        else
            half = 28;
        dx = x - cx;
        if (dx < 0)
            dx = -dx;
        if (dx <= half) {
            s32 inner = half - 4;

            if (dx > inner || y < 12)
                return 6;
            if (dx <= 1 || (y >= 44 && y <= 46) || (y >= 58 && y <= 60))
                return 6;
            if (dx <= 9 && y >= 50 && y <= 56)
                return 9;
            if (dx <= 9 && y >= 20 && y <= 30)
                return 8;
            if (y >= 62)
                return 9;
            return (dx > 14) ? 8 : 7;
        }
    }
    /* stone wall blocks */
    row = y / 12;
    off = (row & 1) ? 16 : 0;
    if (y % 12 == 0)
        return 3;
    if ((x + off) % 32 == 0)
        return 3;
    if (((x * 7 + y * 3 + row * 5) & 31) == 0)
        return 2;
    if (((x * 5 + y * 11) & 63) == 0)
        return 3;
    return 1;
}

static void BuildBackdrop(void)
{
    u32 *vram = (u32 *)(VRAM + 0x4000);
    u16 *map = sBackdropMap;
    s32 tx;
    s32 ty;
    s32 px;
    s32 py;

    for (ty = 0; ty < 32; ty++)
        for (tx = 0; tx < 32; tx++)
            map[ty * 32 + tx] = 0;
    for (ty = 0; ty < 20; ty++) {
        for (tx = 0; tx < 30; tx++) {
            u32 tileIndex = (u32)(ty * 30 + tx);

            for (py = 0; py < 8; py++) {
                u32 word = 0;

                for (px = 0; px < 8; px++) {
                    u8 color = BgPixelAt(tx * 8 + px, ty * 8 + py);

                    word |= (u32)(color & 15) << (px * 4);
                }
                vram[tileIndex * 8 + (u32)py] = word;
            }
            map[ty * 32 + tx] = (u16)(tileIndex & 0x3FF);
        }
    }
    CopyBgTilemapBufferToVram(BG_BACKDROP);
}

static void ArtPixel(s32 x, s32 y, u8 c)
{
    if (x >= 0 && x < RF_ART_W && y >= 0 && y < RF_ART_H)
        sUi.art[y * RF_ART_W + x] = c;
}

static void ArtClear(void)
{
    s32 i;

    for (i = 0; i < RF_ART_W * RF_ART_H; i++)
        sUi.art[i] = 0;
}

static void ArtRect(s32 x, s32 y, s32 w, s32 h, u8 c)
{
    s32 i;
    s32 j;

    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++)
            ArtPixel(x + i, y + j, c);
}

static void ArtEllipse(s32 cx, s32 cy, s32 rx, s32 ry, u8 c)
{
    s32 x;
    s32 y;
    s32 rx2;
    s32 ry2;

    if (rx <= 0 || ry <= 0)
        return;
    rx2 = rx * rx;
    ry2 = ry * ry;
    for (y = -ry; y <= ry; y++) {
        for (x = -rx; x <= rx; x++) {
            if (x * x * ry2 + y * y * rx2 <= rx2 * ry2)
                ArtPixel(cx + x, cy + y, c);
        }
    }
}

static void ArtTrapezoid(s32 y0, s32 y1, s32 xt0, s32 xt1, s32 xb0, s32 xb1, u8 c)
{
    s32 y;
    s32 x;
    s32 h = y1 - y0;

    if (h <= 0)
        return;
    for (y = y0; y <= y1; y++) {
        s32 t = y - y0;
        s32 x0 = xt0 + ((xb0 - xt0) * t) / h;
        s32 x1 = xt1 + ((xb1 - xt1) * t) / h;

        for (x = x0; x <= x1; x++)
            ArtPixel(x, y, c);
    }
}

static void ArtToTiles(u8 *tiles)
{
    s32 tx;
    s32 ty;
    s32 px;
    s32 py;

    for (ty = 0; ty < 8; ty++) {
        for (tx = 0; tx < 8; tx++) {
            u32 *t = (u32 *)(tiles + (ty * 8 + tx) * 32);

            for (py = 0; py < 8; py++) {
                u32 word = 0;

                for (px = 0; px < 8; px++) {
                    u8 color = sUi.art[(ty * 8 + py) * RF_ART_W + tx * 8 + px];

                    word |= (u32)(color & 15) << (px * 4);
                }
                t[py] = word;
            }
        }
    }
}

/* Luther: Augustinian habit, tonsure, a book, turned toward Tetzel. */
static void BuildLutherArt(void)
{
    ArtClear();
    /* hood behind the head */
    ArtEllipse(32, 22, 13, 13, 9);
    /* robe and folds */
    ArtTrapezoid(30, 63, 18, 44, 8, 56, 1);
    ArtTrapezoid(36, 63, 27, 31, 20, 26, 2);
    ArtTrapezoid(36, 63, 38, 41, 40, 44, 2);
    /* sleeve and raised arm */
    ArtTrapezoid(32, 46, 16, 22, 8, 20, 1);
    ArtTrapezoid(34, 42, 42, 50, 50, 58, 1);
    /* rope belt */
    ArtRect(14, 48, 36, 2, 8);
    ArtRect(30, 48, 3, 5, 8);
    /* collar */
    ArtTrapezoid(28, 33, 26, 38, 22, 42, 11);
    /* head: hair ring, face, tonsure */
    ArtEllipse(32, 19, 10, 9, 4);
    ArtEllipse(32, 22, 8, 8, 3);
    ArtEllipse(32, 13, 4, 3, 3);
    /* face */
    ArtRect(32, 20, 2, 2, 5);
    ArtRect(38, 20, 2, 2, 5);
    ArtRect(34, 25, 4, 1, 5);
    ArtEllipse(27, 24, 2, 2, 10);
    /* book and hand */
    ArtRect(44, 36, 13, 15, 5);
    ArtRect(45, 37, 11, 13, 7);
    ArtRect(47, 39, 8, 9, 6);
    ArtRect(50, 39, 1, 9, 7);
    ArtEllipse(56, 45, 3, 3, 3);
    /* shoes */
    ArtRect(14, 60, 12, 4, 5);
    ArtRect(38, 60, 12, 4, 5);
}

/* Tetzel: Dominican habit, red cap, indulgence sheet and money chest. */
static void BuildTetzelArt(void)
{
    ArtClear();
    /* black hood behind the head */
    ArtEllipse(32, 22, 13, 13, 6);
    /* white robe and shadows */
    ArtTrapezoid(30, 63, 18, 44, 8, 56, 1);
    ArtTrapezoid(36, 63, 24, 26, 18, 22, 2);
    ArtTrapezoid(40, 63, 38, 41, 42, 46, 2);
    /* black cloak over shoulders */
    ArtTrapezoid(29, 42, 18, 44, 12, 52, 6);
    /* white scapular */
    ArtRect(29, 40, 8, 20, 1);
    ArtRect(31, 40, 1, 20, 2);
    /* belt */
    ArtRect(14, 49, 36, 2, 8);
    /* collar */
    ArtTrapezoid(27, 31, 24, 40, 21, 43, 9);
    /* head: grey hair, face, red cap */
    ArtEllipse(32, 19, 10, 9, 12);
    ArtEllipse(32, 22, 8, 8, 3);
    ArtEllipse(32, 11, 9, 4, 4);
    ArtRect(21, 12, 22, 2, 4);
    /* face */
    ArtRect(25, 20, 2, 2, 5);
    ArtRect(31, 20, 2, 2, 5);
    ArtRect(26, 25, 8, 1, 5);
    ArtRect(26, 24, 1, 1, 5);
    ArtRect(33, 24, 1, 1, 5);
    ArtEllipse(24, 24, 2, 2, 10);
    ArtEllipse(39, 24, 2, 2, 10);
    /* raised arm and indulgence sheet on the left */
    ArtTrapezoid(32, 40, 12, 20, 6, 16, 6);
    ArtRect(1, 26, 13, 15, 5);
    ArtRect(2, 27, 11, 13, 13);
    ArtEllipse(7, 34, 2, 2, 11);
    ArtRect(7, 30, 1, 8, 6);
    ArtRect(3, 33, 9, 1, 6);
    ArtEllipse(14, 36, 3, 3, 3);
    /* money chest bottom right */
    ArtRect(42, 46, 20, 16, 5);
    ArtRect(43, 47, 18, 14, 8);
    ArtRect(43, 50, 18, 2, 7);
    ArtRect(43, 57, 18, 2, 7);
    ArtRect(50, 52, 3, 4, 14);
    ArtEllipse(57, 45, 3, 3, 3);
    /* shoes */
    ArtRect(14, 60, 12, 4, 5);
    ArtRect(38, 60, 12, 4, 5);
}

static void UploadSpriteTiles(const u8 *tiles, const u16 *pal,
                              u16 tileTag, u16 palTag)
{
    struct SpriteSheet sheet;
    struct SpritePalette sp;

    sheet.data = tiles;
    sheet.size = 2048;
    sheet.tag = tileTag;
    LoadSpriteSheet(&sheet);

    sp.data = pal;
    sp.tag = palTag;
    LoadSpritePalette(&sp);
}

static void CreateSprites(void)
{
    u8 id;

    BuildLutherArt();
    ArtToTiles(sUi.tiles);
    UploadSpriteTiles(sUi.tiles, sLutherPal, RF_TILE_TAG_LUTHER, RF_PAL_TAG_LUTHER);

    BuildTetzelArt();
    ArtToTiles(sUi.tiles);
    UploadSpriteTiles(sUi.tiles, sTetzelPal, RF_TILE_TAG_TETZEL, RF_PAL_TAG_TETZEL);

    id = CreateSprite(&sTplLuther, 44, 78, 0);
    sUi.spriteLuther = (id < MAX_SPRITES) ? id : RF_SPRITE_NONE;
    id = CreateSprite(&sTplTetzel, 176, 52, 0);
    sUi.spriteTetzel = (id < MAX_SPRITES) ? id : RF_SPRITE_NONE;
}

static void UpdateShake(void)
{
    u8 id = RF_SPRITE_NONE;

    if (sUi.shakeTimer == 0)
        return;
    sUi.shakeTimer--;
    if (sUi.shakeSide == 1)
        id = sUi.spriteLuther;
    else if (sUi.shakeSide == 2)
        id = sUi.spriteTetzel;
    if (id != RF_SPRITE_NONE) {
        if (sUi.shakeTimer == 0)
            gSprites[id].x2 = 0;
        else
            gSprites[id].x2 = (sUi.shakeTimer & 1) ? 3 : -3;
    }
}

/* ---------- init and exit ---------- */

static void DebateInitScreen(void)
{
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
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
    SetBgTilemapBuffer(BG_BACKDROP, sBackdropMap);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    LoadPalette(sBgPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sUiPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    BuildBackdrop();
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(BG_TEXT);
    ShowBg(BG_BACKDROP);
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
        CreateSprites();
        RedrawStatus();
        break;
    case 3:
        SetVBlankCallback(VBlankCB_Debate);
        break;
    case 4:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    default:
        if (gPaletteFade.active)
            break;
        StartTurn();
        return;
    }
    sUi.initState++;
    (void)taskId;
}

static void Task_DebateExit(u8 taskId)
{
    if (gPaletteFade.active)
        return;
    if (sUi.spriteLuther != RF_SPRITE_NONE)
        DestroySprite(&gSprites[sUi.spriteLuther]);
    if (sUi.spriteTetzel != RF_SPRITE_NONE)
        DestroySprite(&gSprites[sUi.spriteTetzel]);
    DestroyTask(taskId);
    FreeAllWindowBuffers();
    gSpecialVar_Result = (sUi.debate.outcome == RF_OUTCOME_VICTORY)
        ? RF_SCRIPT_RESULT_VICTORY
        : RF_SCRIPT_RESULT_DEFEAT;
    Free(sUiPtr);
    sUiPtr = NULL;
    sBackdropMap = NULL;
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

/* ---------- input ---------- */

static void OpenArgGrid(void)
{
    BuildArgList();
    if (sUi.argCount == 0) {
        EnterAct();
        return;
    }
    DrawArgGrid();
}

static void ChooseAction(u8 act)
{
    switch (act) {
    case ACT_ARGUE:
        sUi.flow = FLOW_ARG_FIRST;
        sUi.pendingArg = RF_NO_ARG;
        sUi.pendingEv = -1;
        sUi.argSel = 0;
        OpenArgGrid();
        break;
    case ACT_CITE:
        sUi.flow = FLOW_EV_FIRST;
        sUi.pendingEv = -1;
        BuildEvList();
        DrawEvGrid();
        break;
    case ACT_NOTES:
        PlaySE(SE_SELECT);
        OpenSources();
        break;
    default:
        MsgReset();
        MsgAdd(sTxtHint1);
        MsgAdd(sTxtHint2);
        MsgAdd(sTxtHint3);
        MsgShow(MSG_AFTER_ENTER_ACT);
        break;
    }
}

static void GridMove(u8 *sel, u8 count)
{
    if (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_LEFT)) {
        PlaySE(SE_SELECT);
        *sel = (*sel == 0) ? (u8)(count - 1) : (u8)(*sel - 1);
    } else if (JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_RIGHT)) {
        PlaySE(SE_SELECT);
        *sel = (u8)((*sel + 1) % count);
    }
}

static void HandleAct(void)
{
    if (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_DOWN))
        sUi.actSel ^= 2;
    else if (JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT))
        sUi.actSel ^= 1;
    else if (JOY_NEW(A_BUTTON)) {
        PlaySE(SE_SELECT);
        ChooseAction(sUi.actSel);
        return;
    } else if (JOY_NEW(START_BUTTON)) {
        PlaySE(SE_SELECT);
        OpenSources();
        return;
    } else {
        return;
    }
    PlaySE(SE_SELECT);
    ClearBottomWindows();
    DrawPrompt();
    DrawActWindow();
}

static void ArgConfirmed(u8 ai)
{
    if (sUi.flow == FLOW_EV_FIRST) {
        if (sUi.pendingEv >= 0 && !EvidenceSupports((u8)sUi.pendingEv, ai)) {
            sUi.pendingArg = ai;
            sUi.warnReturn = UI_ARGS;
            sUi.state = UI_WARN;
            ClearBottomWindows();
            FrameWindow(WIN_WARN, 224, 40, RF_C_FILL, RF_C_GOLD);
            PrintAt(WIN_WARN, 8, 1, sTxtWarn1, sColWhite);
            PrintAt(WIN_WARN, 8, 13, sTxtWarn2, sColWhite);
            PrintAt(WIN_WARN, 8, 25, sTxtWarn3, sColGrey);
            ShowWindowDone(WIN_WARN);
        } else {
            SpeakSelected(ai, sUi.pendingEv);
        }
    } else {
        sUi.pendingArg = ai;
        BuildEvList();
        DrawEvGrid();
    }
}

static void HandleResp(void)
{
    GridMove(&sUi.respSel, 4);
    if (JOY_NEW(A_BUTTON)) {
        PlaySE(SE_SELECT);
        switch (sUi.respSel) {
        case 0:
            DoResponse(RF_DEFENCE_REBUT, -1);
            break;
        case 1:
            sUi.flow = FLOW_DEF_CITE;
            sUi.pendingEv = -1;
            BuildEvList();
            DrawEvGrid();
            break;
        case 2:
            DoResponse(RF_DEFENCE_DISTINGUISH, -1);
            break;
        default:
            DoResponse(RF_DEFENCE_CONCEDE, -1);
            break;
        }
    } else if (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_LEFT)
               || JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_RIGHT)) {
        DrawRespWindow();
    }
}

static void EvConfirmed(s8 ev)
{
    if (sUi.flow == FLOW_EV_FIRST) {
        sUi.pendingEv = ev;
        sUi.argSel = 0;
        BuildArgList();
        if (sUi.argCount == 0) {
            EnterAct();
            return;
        }
        DrawArgGrid();
        return;
    }
    if (sUi.flow == FLOW_DEF_CITE) {
        sUi.pendingEv = ev;
        if (ev >= 0 && !EvidenceSupportsDefence((u8)ev)) {
            sUi.warnReturn = UI_EV;
            sUi.state = UI_WARN;
            ClearBottomWindows();
            FrameWindow(WIN_WARN, 224, 40, RF_C_FILL, RF_C_GOLD);
            PrintAt(WIN_WARN, 8, 1, sTxtWarn1, sColWhite);
            PrintAt(WIN_WARN, 8, 13, sTxtWarn2, sColWhite);
            PrintAt(WIN_WARN, 8, 25, sTxtWarn3, sColGrey);
            ShowWindowDone(WIN_WARN);
        } else {
            DoResponse(RF_DEFENCE_CITE, ev);
        }
        return;
    }
    sUi.pendingEv = ev;
    if (ev >= 0 && !EvidenceSupports((u8)ev, sUi.pendingArg)) {
        sUi.warnReturn = UI_EV;
        sUi.state = UI_WARN;
        ClearBottomWindows();
        FrameWindow(WIN_WARN, 224, 40, RF_C_FILL, RF_C_GOLD);
        PrintAt(WIN_WARN, 8, 1, sTxtWarn1, sColWhite);
        PrintAt(WIN_WARN, 8, 13, sTxtWarn2, sColWhite);
        PrintAt(WIN_WARN, 8, 25, sTxtWarn3, sColGrey);
        ShowWindowDone(WIN_WARN);
    } else {
        SpeakSelected(sUi.pendingArg, ev);
    }
}

static void HandleSources(void)
{
    if (sUi.srcCount == 0) {
        if (JOY_NEW(B_BUTTON) || JOY_NEW(START_BUTTON) || JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            CloseSources();
        }
        return;
    }
    if (JOY_NEW(DPAD_LEFT)) {
        PlaySE(SE_SELECT);
        sUi.srcIdx = (sUi.srcIdx == 0) ? (u8)(sUi.srcCount - 1) : (u8)(sUi.srcIdx - 1);
        BuildSourcePages();
        DrawSourcePage();
    } else if (JOY_NEW(DPAD_RIGHT)) {
        PlaySE(SE_SELECT);
        sUi.srcIdx = (u8)((sUi.srcIdx + 1) % sUi.srcCount);
        BuildSourcePages();
        DrawSourcePage();
    } else if (JOY_NEW(A_BUTTON)) {
        PlaySE(SE_SELECT);
        if (sUi.srcPage + 1 < sUi.srcPageCount) {
            sUi.srcPage++;
        } else {
            sUi.srcCard ^= 1;
            BuildSourcePages();
        }
        DrawSourcePage();
    } else if (JOY_NEW(B_BUTTON) || JOY_NEW(START_BUTTON)) {
        PlaySE(SE_SELECT);
        CloseSources();
    }
}

static void Task_Debate(u8 taskId)
{
    UpdateShake();
    switch (sUi.state) {
    case UI_INIT:
        Task_DebateInit(taskId);
        break;
    case UI_MSG:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            sUi.pageIdx++;
            if (sUi.pageIdx >= sUi.pageCount)
                AfterMessages();
            else
                DrawMessage();
        }
        break;
    case UI_ACT:
        HandleAct();
        break;
    case UI_RESP:
        HandleResp();
        break;
    case UI_ARGS:
        if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            if (sUi.flow == FLOW_EV_FIRST) {
                BuildEvList();
                sUi.pendingEv = -1;
                DrawEvGrid();
            } else {
                EnterAct();
            }
        } else if (sUi.argCount > 0) {
            GridMove(&sUi.argSel, sUi.argCount);
            if (JOY_NEW(A_BUTTON)) {
                PlaySE(SE_SELECT);
                sUi.pendingArg = sUi.argIndices[sUi.argSel];
                ArgConfirmed(sUi.pendingArg);
            } else if (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_LEFT)
                       || JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_RIGHT)) {
                DrawArgGrid();
            }
        }
        break;
    case UI_EV:
        if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            if (sUi.flow == FLOW_EV_FIRST)
                EnterAct();
            else if (sUi.flow == FLOW_DEF_CITE)
                EnterResponse();
            else
                DrawArgGrid();
        } else {
            u8 total = (u8)(sUi.evCount + 1);

            GridMove(&sUi.evSel, total);
            if (JOY_NEW(A_BUTTON)) {
                s8 ev = (sUi.evSel == 0) ? -1 : (s8)sUi.evIndices[sUi.evSel - 1];

                PlaySE(SE_SELECT);
                EvConfirmed(ev);
            } else if (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_LEFT)
                       || JOY_NEW(DPAD_DOWN) || JOY_NEW(DPAD_RIGHT)) {
                DrawEvGrid();
            }
        }
        break;
    case UI_WARN:
        if (JOY_NEW(A_BUTTON)) {
            PlaySE(SE_SELECT);
            if (sUi.flow == FLOW_DEF_CITE)
                DoResponse(RF_DEFENCE_CITE, sUi.pendingEv);
            else
                SpeakSelected(sUi.pendingArg, sUi.pendingEv);
        } else if (JOY_NEW(B_BUTTON)) {
            PlaySE(SE_SELECT);
            if (sUi.warnReturn == UI_ARGS) {
                sUi.state = UI_ARGS;
                DrawArgGrid();
            } else {
                sUi.state = UI_EV;
                BuildEvList();
                DrawEvGrid();
            }
        }
        break;
    case UI_SOURCES:
        HandleSources();
        break;
    case UI_EXIT:
        Task_DebateExit(taskId);
        break;
    }
}
