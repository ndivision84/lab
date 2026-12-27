#include "level.h"

LevelSpec makeLevel55() {
    LevelSpec s;
    s.id = 55;
    s.name = "Sector 55";
    s.intro_text = "Level 55 - test sector. Bright yellow walls, six loops. Collect artifacts, take the key, escape.";
    s.intro_art = "  ____  \n | 55 | \n |____| ";
    s.loops = 6;
    s.training = false;
    s.seed_base = 0x55005500u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.key_color = TextRenderer::BRIGHT_RED;
    s.exit_color = TextRenderer::BRIGHT_CYAN;
    s.hint_floor = TextRenderer::BLUE;
    s.art_colors[0] = TextRenderer::BRIGHT_GREEN;
    s.art_colors[1] = TextRenderer::BRIGHT_CYAN;
    s.art_colors[2] = TextRenderer::BRIGHT_RED;
    s.art_colors[3] = TextRenderer::BRIGHT_MAGENTA;
    s.art_colors[4] = TextRenderer::WHITE;
    s.algo = 0;
    s.algo_name = "Recursive Backtracking (DFS)";
    s.algo_desc = "Depth-first search with a stack. Produces a perfect maze with a single unique path between any two cells. K random extra walls may be removed afterwards to add loops and shortcuts (K=0 gives a perfect maze).";
    s.algo_formula = "E = T + R_K,  T = DFS_tree(V),  |R_K| = K";
    return s;
}
