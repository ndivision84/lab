#include "level.h"

LevelSpec makeLevel02() {
    LevelSpec s;
    s.id = 2;
    s.name = "Morana's Frozen Columns";
    s.intro_text = "Year 1922. The tomb of the forgotten pharaoh. Collect five relics, take the sun key, and escape before the curse awakens.";
    s.intro_art = "   .-'-.   \n  /     \\  \n |  ___  | \n  \\_____/  ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x1234ABCDu;
    s.wall_color = TextRenderer::BROWN;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.key_color = TextRenderer::YELLOW;
    s.exit_color = TextRenderer::BRIGHT_GREEN;
    s.hint_floor = TextRenderer::DARK_GRAY;
    s.art_colors[0] = TextRenderer::BRIGHT_RED;
    s.art_colors[1] = TextRenderer::BRIGHT_MAGENTA;
    s.art_colors[2] = TextRenderer::BRIGHT_CYAN;
    s.art_colors[3] = TextRenderer::YELLOW;
    s.art_colors[4] = TextRenderer::WHITE;
    s.algo = 21;
    s.algo_name = "Vertical Sidewinder";
    s.algo_desc = "Same idea as Sidewinder but column-by-column: each column carves south at random, closing runs and carving west. Produces vertical corridors with sparse western doors.";
    s.algo_formula = "E = span(V) by column runs + west connections";
    s.series = 2;
    return s;
}
