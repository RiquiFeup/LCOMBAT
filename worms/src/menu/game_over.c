#include "game_over.h"

#include "renderer.h"
#include "font.h"
#include "assets.h"
#include "config.h"

static const uint32_t team_colors[2] = { COLOR_TEAM_RED, COLOR_TEAM_BLUE };
static const char *const team_names[2] = { "RED", "BLU" };

static void draw_panel(const Font *f, int px, int py, int team, int winner_team) {
    renderer_draw_rect(px - 2, py - 2,
                       GAME_OVER_PANEL_W + 4, GAME_OVER_PANEL_H + 4, team_colors[team]);
    renderer_draw_rect(px, py, GAME_OVER_PANEL_W, GAME_OVER_PANEL_H, COLOR_HUD_BG);

    const char *name = team_names[team];
    int nw = font_measure_string(f, name);
    font_draw_string(f, name,
                     px + (GAME_OVER_PANEL_W - nw) / 2,
                     py + GAME_OVER_TEAM_NAME_OFFSET_Y);

    if (winner_team < 0) {
        const char *msg = "DRAW";
        int mw = font_measure_string(f, msg);
        font_draw_string(f, msg, px + (GAME_OVER_PANEL_W - mw) / 2,
                         py + GAME_OVER_LOSE_MSG_OFFSET_Y);
    } else if (team == winner_team) {
        const char *line1 = "WINNER WINNER";
        const char *line2 = "CHICKEN DINNER";
        int w1 = font_measure_string(f, line1);
        int w2 = font_measure_string(f, line2);
        font_draw_string(f, line1, px + (GAME_OVER_PANEL_W - w1) / 2,
                         py + GAME_OVER_WIN_LINE1_OFFSET_Y);
        font_draw_string(f, line2, px + (GAME_OVER_PANEL_W - w2) / 2,
                         py + GAME_OVER_WIN_LINE2_OFFSET_Y);
    } else {
        const char *msg = "GAME OVER";
        int mw = font_measure_string(f, msg);
        font_draw_string(f, msg, px + (GAME_OVER_PANEL_W - mw) / 2,
                         py + GAME_OVER_LOSE_MSG_OFFSET_Y);
    }
}

void game_over_draw(int winner_team) {
    const Font *f = assets_get_font();
    if (f == NULL) return;

    int total_w = 2 * GAME_OVER_PANEL_W + GAME_OVER_PANEL_GAP;
    int start_x = (SCREEN_W - total_w) / 2;
    int py = (SCREEN_H - GAME_OVER_PANEL_H) / 2;

    for (int team = 0; team < 2; team++) {
        int px = start_x + team * (GAME_OVER_PANEL_W + GAME_OVER_PANEL_GAP);
        draw_panel(f, px, py, team, winner_team);
    }

    const char *hint = "PRESS ENTER";
    int hw = font_measure_string(f, hint);
    font_draw_string(f, hint, (SCREEN_W - hw) / 2,
                     py + GAME_OVER_PANEL_H + GAME_OVER_HINT_OFFSET_Y);
}

GameOverAction game_over_update(bool confirm) {
    if (confirm) return GAME_OVER_ACTION_QUIT;
    return GAME_OVER_ACTION_NONE;
}
