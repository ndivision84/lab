#include "level.h"

LevelSpec makeLevel17() {
    LevelSpec s;
    s.id = 17;
    s.name = "Emerald Observatory";
    s.intro_text = "Level 17 - Braid. Dead-end removal makes green rings with loops.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x17171717u;
    s.wall_color = TextRenderer::BRIGHT_GREEN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 7;
    s.algo_name = "Braid (dead-end removal)";
    s.algo_desc = "DFS tree with every dead-end removed; loops and multiple paths.";
    s.algo_formula = "E = T + braid, T = DFS_tree(V), deg(v) >= 2";
    return s;
}
