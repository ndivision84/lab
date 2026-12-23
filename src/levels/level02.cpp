#include "level.h"

LevelSpec makeLevel02() {
    LevelSpec s;
    s.id = 2;
    s.name = "Ancient Tomb";
    s.intro_text = "Year 1922. The tomb of the forgotten pharaoh. Collect five relics, take the sun key, and escape before the curse awakens.";
    s.intro_art = "   .-'-.   \n  /     \\  \n |  ___  | \n  \\_____/  ";
    s.loops = 3;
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
    s.algo = 0;
    s.algo_name = "Recursive Backtracking (DFS)";
    s.algo_desc = "Depth-first search produces a spanning tree; 3 random walls are removed to add loops and shortcuts.";
    s.algo_formula = "E = T + R_3,  T = DFS_tree(V),  |R_3| = 3";
    return s;
}
