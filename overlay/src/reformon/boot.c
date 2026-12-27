/*
 * Reformon boot screen: original title, continue and new game.
 *
 * Called from InitMainCallbacks in src/main.c instead of the FireRed
 * copyright screen. The screen uses the base ROM's font and window code
 * only; the title art is generated from the glyph tables below, so no
 * retail graphics are added. A new game starts directly as Martin Luther
 * in Wittenberg: the Oak speech, the controls guide and both naming
 * screens are skipped.
 */

#include "global.h"
#include "bg.h"
#include "gflib.h"
#include "graphics.h"
#include "load_save.h"
#include "m4a.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "save.h"
#include "sound.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "constants/global.h"
#include "constants/songs.h"

#include "reformon/boot.h"

enum {
    BOOT_BG_TEXT = 0,
    BOOT_BG_ART = 1
};

enum {
    BOOT_WIN_TEXT = 0,
    BOOT_WIN_COUNT
};

enum {
    BOOT_STATE_INIT = 0,
    BOOT_STATE_FADE_IN,
    BOOT_STATE_RUN,
    BOOT_STATE_FADE_OUT
};

enum {
    BOOT_ACTION_NEW_GAME = 0,
    BOOT_ACTION_CONTINUE
};

#define BOOT_LINE_MAX_W 224
#define BOOT_ART_X0 2
#define BOOT_ART_Y0 4
#define BOOT_ART_W 27
#define BOOT_ART_H 5
#define BOOT_LOGO_X 19
#define BOOT_LOGO_Y 32
#define BOOT_BLOCK 4
#define BOOT_LETTER_STEP 26
#define BOOT_GLYPH_W 5
#define BOOT_GLYPH_H 7
#define BOOT_LOGO_W 202
#define BOOT_UNDERLINE_Y 66
#define BOOT_SHADOW 2

static const u8 sTxtSubtitle[] = _("A debate on indulgences");
static const u8 sTxtNewGame[] = _("NEW GAME");
static const u8 sTxtContinue[] = _("CONTINUE");
static const u8 sTxtStart[] = _("A: start");
static const u8 sTxtSelect[] = _("A: start   UP/DOWN: select");
static const u8 sTxtCursor[] = _(">");
static const u8 sPlayerName[] = _("LUTHER");
static const u8 sRivalName[] = _("TETZEL");

/* Title screen colours, loaded in palette 0. Index 1 is the background,
 * 2 the title gold and 3 the title shadow. */
static const u16 sArtPal[16] = {
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(31, 26, 10), RGB(1, 1, 4),
    RGB(31, 31, 28), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9),
    RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9), RGB(3, 4, 9)
};

/* Text palette for the window, loaded in palette 15. Index 1 is white
 * text, 10 is the black shadow, 0 is the transparent window fill. */
static const u16 sTextPal[16] = {
    RGB(3, 4, 9), RGB(31, 31, 31), RGB(2, 2, 3), RGB(25, 25, 25),
    RGB(31, 14, 14), RGB(31, 23, 12), RGB(10, 24, 10), RGB(18, 30, 18),
    RGB(10, 14, 25), RGB(20, 24, 30), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0)
};

static const ALIGNED(4) u8 sTextColors[3] = {0, 1, 10};

static const struct BgTemplate sBgTemplates[] = {
    {
        .bg = BOOT_BG_TEXT,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 1,
    }, {
        .bg = BOOT_BG_ART,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    }
};

static const struct WindowTemplate sWindowTemplates[BOOT_WIN_COUNT + 1] = {
    [BOOT_WIN_TEXT] = {
        .bg = BOOT_BG_TEXT,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 20,
        .paletteNum = 15,
        .baseBlock = 0x001
    },
    [BOOT_WIN_COUNT] = DUMMY_WIN_TEMPLATE
};

/* 5x7 block glyphs for the title "REFORMON". Bit 4 is the left column. */
static const u8 sGlyphR[BOOT_GLYPH_H] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
static const u8 sGlyphE[BOOT_GLYPH_H] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
static const u8 sGlyphF[BOOT_GLYPH_H] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
static const u8 sGlyphO[BOOT_GLYPH_H] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
static const u8 sGlyphM[BOOT_GLYPH_H] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
static const u8 sGlyphN[BOOT_GLYPH_H] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};

static const u8 *const sLogoGlyphs[] = {
    sGlyphR, sGlyphE, sGlyphF, sGlyphO, sGlyphR, sGlyphM, sGlyphO, sGlyphN
};

typedef struct {
    u8 state;
    u8 initState;
    u8 menuSel;
    u8 saveExists;
    u8 exitAction;
    u8 buf[BOOT_LINE_MAX_W];
} BootState;

static BootState *sBootPtr;
static u16 *sArtMap;

#define sBoot (*sBootPtr)

static void BootInitScreen(void);
static void BootHandleInput(void);
static void BootExit(void);
static void VBlankCB_Boot(void);
static void CB2_Boot(void);

static bool32 LogoGoldAt(s32 x, s32 y)
{
    s32 dx;
    s32 dy;
    u32 i;

    if (y >= BOOT_UNDERLINE_Y && y < BOOT_UNDERLINE_Y + 3
        && x >= BOOT_LOGO_X && x < BOOT_LOGO_X + BOOT_LOGO_W)
        return TRUE;

    dx = x - BOOT_LOGO_X;
    dy = y - BOOT_LOGO_Y;
    if (dx < 0 || dy < 0 || dy >= BOOT_GLYPH_H * BOOT_BLOCK)
        return FALSE;

    for (i = 0; i < ARRAY_COUNT(sLogoGlyphs); i++) {
        s32 lx = dx - (s32)i * BOOT_LETTER_STEP;

        if (lx >= 0 && lx < BOOT_GLYPH_W * BOOT_BLOCK) {
            u32 col = (u32)lx / BOOT_BLOCK;
            u32 row = (u32)dy / BOOT_BLOCK;

            return (sLogoGlyphs[i][row] & (1 << (BOOT_GLYPH_W - 1 - col))) != 0;
        }
    }
    return FALSE;
}

static u8 LogoPixelAt(s32 x, s32 y)
{
    if (LogoGoldAt(x, y))
        return 2;
    if (LogoGoldAt(x - BOOT_SHADOW, y - BOOT_SHADOW))
        return 3;
    return 1;
}

static void BuildArtTiles(void)
{
    u32 *vram = (u32 *)(VRAM + 0x8000);
    u32 tx;
    u32 ty;
    u32 px;
    u32 py;
    u32 idx;

    /* Tile 0 is the solid background colour. */
    for (py = 0; py < 8; py++)
        vram[py] = 0x11111111;

    for (ty = 0; ty < BOOT_ART_H; ty++) {
        for (tx = 0; tx < BOOT_ART_W; tx++) {
            idx = 1 + ty * BOOT_ART_W + tx;
            for (py = 0; py < 8; py++) {
                u32 word = 0;

                for (px = 0; px < 8; px++) {
                    s32 x = (s32)(BOOT_ART_X0 + tx) * 8 + (s32)px;
                    s32 y = (s32)(BOOT_ART_Y0 + ty) * 8 + (s32)py;
                    u8 color = LogoPixelAt(x, y);

                    word |= (u32)color << (px * 4);
                }
                vram[idx * 8 + py] = word;
            }
            sArtMap[(BOOT_ART_Y0 + ty) * 32 + (BOOT_ART_X0 + tx)] = idx;
        }
    }
}

static void VBlankCB_Boot(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void PrintAt(u8 x, u8 y, const u8 *text)
{
    AddTextPrinterParameterized4(BOOT_WIN_TEXT, FONT_NORMAL, x, y, 0, 3, sTextColors, 0, text);
}

static void PrintCentered(u8 y, const u8 *text)
{
    s32 w = GetStringWidth(FONT_NORMAL, text, 0);

    PrintAt((u8)((240 - w) / 2), y, text);
}

static void DrawTitle(void)
{
    s32 w;

    FillWindowPixelBuffer(BOOT_WIN_TEXT, PIXEL_FILL(0));
    PrintCentered(76, sTxtSubtitle);

    if (sBoot.saveExists) {
        u8 i;

        for (i = 0; i < 2; i++) {
            const u8 *label = (i == 0) ? sTxtContinue : sTxtNewGame;
            s32 y = 94 + i * 16;

            w = GetStringWidth(FONT_NORMAL, label, 0);
            PrintAt((u8)((240 - w) / 2), (u8)y, label);
            if (sBoot.menuSel == i)
                PrintAt((u8)((240 - w) / 2 - 12), (u8)y, sTxtCursor);
        }
        PrintCentered(138, sTxtSelect);
    } else {
        w = GetStringWidth(FONT_NORMAL, sTxtNewGame, 0);
        PrintAt((u8)((240 - w) / 2), 102, sTxtNewGame);
        PrintAt((u8)((240 - w) / 2 - 12), 102, sTxtCursor);
        PrintCentered(138, sTxtStart);
    }
    PutWindowTilemap(BOOT_WIN_TEXT);
    CopyWindowToVram(BOOT_WIN_TEXT, COPYWIN_FULL);
}

static void BootInitScreen(void)
{
    void *vram = (void *)VRAM;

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
    SetBgTilemapBuffer(BOOT_BG_ART, sArtMap);
    FillBgTilemapBufferRect_Palette0(BOOT_BG_TEXT, 0, 0, 0, 30, 20);
    FillBgTilemapBufferRect_Palette0(BOOT_BG_ART, 0, 0, 0, 30, 20);
    LoadPalette(sArtPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sTextPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    BuildArtTiles();
    CopyBgTilemapBufferToVram(BOOT_BG_ART);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    ShowBg(BOOT_BG_TEXT);
    ShowBg(BOOT_BG_ART);
}

static bool32 BootInit(void)
{
    switch (sBoot.initState) {
    case 0:
        SetVBlankCallback(NULL);
        StartTimer1();
        SeedRngAndSetTrainerId();
        SetSaveBlocksPointers();
        ResetMenuAndMonGlobals();
        Save_ResetSaveCounters();
        LoadGameSave(SAVE_NORMAL);
        if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_INVALID)
            Sav2_ClearSetDefault();
        SetPokemonCryStereo(gSaveBlock2Ptr->optionsSound);
        sBoot.saveExists = (gSaveFileStatus == SAVE_STATUS_OK) ? 1 : 0;
        sBoot.menuSel = sBoot.saveExists ? 0 : 1;
        break;
    case 1:
        BootInitScreen();
        break;
    case 2:
        SetVBlankCallback(VBlankCB_Boot);
        break;
    case 3:
        DrawTitle();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    default:
        sBoot.state = BOOT_STATE_FADE_IN;
        return TRUE;
    }
    sBoot.initState++;
    return FALSE;
}

static void BootHandleInput(void)
{
    if (sBoot.saveExists && (JOY_NEW(DPAD_UP) || JOY_NEW(DPAD_DOWN))) {
        sBoot.menuSel ^= 1;
        PlaySE(SE_SELECT);
        DrawTitle();
    }
    if (JOY_NEW(A_BUTTON) || JOY_NEW(START_BUTTON)) {
        PlaySE(SE_SELECT);
        sBoot.exitAction = (sBoot.saveExists && sBoot.menuSel == 0)
            ? BOOT_ACTION_CONTINUE
            : BOOT_ACTION_NEW_GAME;
        FadeOutBGM(8);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sBoot.state = BOOT_STATE_FADE_OUT;
    }
}

static void BootExit(void)
{
    u8 action = sBoot.exitAction;

    FreeAllWindowBuffers();
    Free(sBootPtr);
    sBootPtr = NULL;
    sArtMap = NULL;
    SetVBlankCallback(NULL);

    if (action == BOOT_ACTION_CONTINUE) {
        SetMainCallback2(CB2_ContinueSavedGame);
    } else {
        StringCopy(gSaveBlock2Ptr->playerName, sPlayerName);
        gSaveBlock2Ptr->playerGender = MALE;
        StringCopy(gSaveBlock1Ptr->rivalName, sRivalName);
        SetMainCallback2(CB2_NewGame);
    }
}

static void CB2_Boot(void)
{
    switch (sBoot.state) {
    case BOOT_STATE_INIT:
        BootInit();
        break;
    case BOOT_STATE_FADE_IN:
        if (!gPaletteFade.active)
            sBoot.state = BOOT_STATE_RUN;
        break;
    case BOOT_STATE_RUN:
        BootHandleInput();
        break;
    case BOOT_STATE_FADE_OUT:
        if (!gPaletteFade.active) {
            BootExit();
            return;
        }
        break;
    }
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void Reformon_BootMain(void)
{
    if (sBootPtr == NULL) {
        u8 *block = AllocZeroed(sizeof(BootState) + 0x804);

        sBootPtr = (BootState *)block;
        sArtMap = (u16 *)(block + ((sizeof(BootState) + 3) & ~3));
        sBoot.state = BOOT_STATE_INIT;
        sBoot.initState = 0;
        sBoot.menuSel = 0;
        sBoot.saveExists = 0;
        sBoot.exitAction = BOOT_ACTION_NEW_GAME;
        PlayBGM(MUS_RF_TITLE);
    }
    CB2_Boot();
}
