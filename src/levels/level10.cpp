#include "level.h"

LevelSpec makeLevel10() {
    LevelSpec s;
    s.id = 10;
    s.name = "Loki's Woven Web";
    s.intro_text = "Level 10 - Braid. DFS tree with every dead-end removed.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x10101010u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::WHITE;
    s.algo = 7;
    s.algo_name = "Braid (dead-end removal)";
    s.algo_desc = "Start from a DFS spanning tree and repeatedly carve one extra wall at every dead-end. Removes all dead-ends; every cell now has degree >= 2. Produces loops and multiple paths.";
    s.algo_formula = "E = T + braid,  T = DFS_tree(V),  deg(v) >= 2";
    s.series = 1;
    return s;
}
