#include "modding.h"
#include "recompconfig.h"

#include "common_structs.h"
#include "defines.h"
#include "main.h"
#include "menus.h"
#include "menu_items.h"
#include "save.h"
#include "save_data.h"
#include "code_800029B0.h"
#include "kart_attributes.h"

#include "cc200.h"

// The game indexes per-CC tables by gCCSelection, so 200cc runs as CC_150 plus this flag.
static bool sIs200cc = false;

// Human karts are also clamped to gKartTopSpeedTable per frame, so it scales with topSpeed.
static f32 sVanillaKartSpeedCap[ARRAY_COUNT(gKartTopSpeedTable)];

// Per-mode cursor limits on the CC column; static in the decomp, so not in its headers.
extern s8 sGameModePlayerColumnDefault[4][3];
extern s8 sGameModePlayerColumnExtra[4][3];

#define CC_MENU_ROW_SPACING 0x12

static s8* current_cc_column(void) {
    return &gGameModeSubMenuColumn[gPlayerCount - 1][gGameModeMenuColumn[gPlayerCount - 1]];
}

static bool current_mode_has_cc(void) {
    s32 mode = gGameModePlayerSelection[gPlayerCount - 1][gGameModeMenuColumn[gPlayerCount - 1]];
    return mode == GRAND_PRIX || mode == VERSUS;
}

// 200cc sits after the last vanilla CC entry, so its slot moves when Extra is unlocked.
static s32 cc200_column(void) {
    return has_unlocked_extra_mode() ? CC_EXTRA + 1 : CC_EXTRA;
}

f32 cc200_speed_scale(void) {
    if (!sIs200cc || (gModeSelection != GRAND_PRIX && gModeSelection != VERSUS)) {
        return 1.0f;
    }
    return (f32) recomp_get_config_double("speed_multiplier");
}

RECOMP_CALLBACK("*", recomp_on_init) void cc200_on_init(void) {
    s32 players;
    s32 column;
    s32 character;

    for (character = 0; character < ARRAY_COUNT(gKartTopSpeedTable); character++) {
        sVanillaKartSpeedCap[character] = gKartTopSpeedTable[character];
    }
    for (players = 0; players < 4; players++) {
        for (column = 0; column < 3; column++) {
            if (sGameModePlayerColumnDefault[players][column] == CC_150) {
                sGameModePlayerColumnDefault[players][column]++;
                sGameModePlayerColumnExtra[players][column]++;
            }
        }
    }
}

#include "assets/label_200cc.inc.c"

#define LABEL_WIDTH 64
#define LABEL_HEIGHT 18

// D_02007728 as a literal: the mod tool can't relocate references to segmented symbols.
#define MENU_TEXTURE_SETUP_DL ((Gfx*) 0x02007728)

// render_menu_textures' draw for a vanilla CC label, minus its decompressed-texture cache lookup.
static Gfx* draw_200cc_label(Gfx* gfx, s32 column, s32 row) {
    gSPDisplayList(gfx++, MENU_TEXTURE_SETUP_DL);
    if (D_8018E7AC[4] != 4) {
        return func_80095E10(gfx, 0, 0x400, 0x400, 0, 0, LABEL_WIDTH, LABEL_HEIGHT, column, row, (u8*) sLabel200cc,
                             LABEL_WIDTH, LABEL_HEIGHT);
    }
    return func_800987D0(gfx, 0, 0, LABEL_WIDTH, LABEL_HEIGHT, column, row, (u8*) sLabel200cc, LABEL_WIDTH,
                         LABEL_HEIGHT);
}

// Menu: draw the 200cc box under the last vanilla CC box, mirroring render_menus' CC case.
static MenuItem* sRenderingItem;

RECOMP_HOOK("render_menus") void cc200_before_render_menus(MenuItem* item) {
    sRenderingItem = item;
}

RECOMP_HOOK_RETURN("render_menus") void cc200_after_render_menus(void) {
    MenuItem* anchor = sRenderingItem;
    s32 anchorType = has_unlocked_extra_mode() ? MAIN_MENU_EXTRA_CC : MAIN_MENU_150CC;
    s32 column;
    s32 row;
    bool selected;

    if (anchor == NULL || anchor->type != anchorType || !anchor->visible || !current_mode_has_cc()) {
        return;
    }
    column = anchor->column;
    row = anchor->row + CC_MENU_ROW_SPACING;
    selected = (gMainMenuSelection >= MAIN_MENU_MODE_SUB_SELECT) && (*current_cc_column() == cc200_column());

    if (selected && gMainMenuSelection > MAIN_MENU_MODE_SUB_SELECT) {
        gDisplayListHead = draw_box_fill(gDisplayListHead, column, row, column + 0x3F, row + 0x11, 0xFF, 0xF9, 0xDC, 0xFF);
    } else if (selected) {
        gDisplayListHead = draw_flash_select_case_slow(gDisplayListHead, column, row, column + 0x3F, row + 0x11);
    } else {
        gDisplayListHead = draw_box_fill(gDisplayListHead, column, row, column + 0x3F, row + 0x11, 1, 1, 1, 0xFF);
    }
    gDisplayListHead = draw_200cc_label(gDisplayListHead, column, row);
}

RECOMP_HOOK_RETURN("setup_game_mode_selected") void cc200_after_mode_selected(void) {
    sIs200cc = current_mode_has_cc() && (*current_cc_column() == cc200_column());
    if (sIs200cc) {
        gCCSelection = CC_150;
        gIsMirrorMode = false;
    }
    D_800E76CC[CC_150] = sIs200cc ? "200(" : "150(";
}

// Results screens label the CC by menu column, which has no vanilla label for the 200cc slot.
static s8 sSavedCcColumn;

static void show_200cc_column_as_150(void) {
    if (sIs200cc) {
        sSavedCcColumn = *current_cc_column();
        *current_cc_column() = CC_150;
    }
}

static void restore_200cc_column(void) {
    if (sIs200cc) {
        *current_cc_column() = sSavedCcColumn;
    }
}

// Hooks `func` so it sees the 200cc column as 150cc while it runs.
#define SHOW_200CC_AS_150_DURING(func)                                       \
    RECOMP_HOOK(#func) void cc200_before_##func(MenuItem* item) {            \
        show_200cc_column_as_150();                                          \
    }                                                                        \
    RECOMP_HOOK_RETURN(#func) void cc200_after_##func(void) {                \
        restore_200cc_column();                                              \
    }

SHOW_200CC_AS_150_DURING(func_800A2EB8) // Race results.
SHOW_200CC_AS_150_DURING(func_800A34A8) // Cup results.

// Gameplay: scale the 150cc stats spawn_player just assigned.
static Player* sSpawningPlayer;

RECOMP_HOOK("spawn_player")
void cc200_before_spawn_player(Player* player, s8 playerIndex, f32 startingRow, f32 startingColumn, f32 arg4, f32 arg5,
                               u16 characterId, s16 playerType) {
    sSpawningPlayer = player;
}

RECOMP_HOOK_RETURN("spawn_player") void cc200_after_spawn_player(void) {
    u16 characterId = sSpawningPlayer->characterId;
    f32 scale = cc200_speed_scale();

    sSpawningPlayer->topSpeed *= scale;
    gKartTopSpeedTable[characterId] = sVanillaKartSpeedCap[characterId] * scale;
}

// Saves: trophies are stored per CC and 200cc has no slot, so skip it rather than overwrite 150cc.
RECOMP_PATCH void func_800B536C(s32 arg0) {
    u8* points;
    u8 tmp;
    s32 tmp2;

    if (sIs200cc) {
        return;
    }
    if (arg0 >= 0) {
        points = &gSaveData.main.saveInfo.grandPrixPoints[gCCSelection];
        tmp = func_800B54EC(gCupSelection, *points);
        tmp2 = 3 - arg0;
        if ((arg0 < 3) && (tmp < (3 - arg0))) {
            *points = func_800B5508(gCupSelection, *points, tmp2);
            write_save_data_grand_prix_points_and_sound_mode();
            update_save_data_backup();
        }
    }
}
