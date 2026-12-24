#include "level.h"

LevelSpec makeLevel34() {
    LevelSpec s;
    s.id = 34;
    s.name = "Broken Temple";
    s.intro_text = "Level 34 - Partial Braid. Some dead-ends stay, some turn into loops.";
    s.intro_art = "   ____\n  |    |\n  |____|\n   ||||";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x34343434u;
    s.wall_color = TextRenderer::BROWN;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 15;
    s.algo_name = "Partial Braid";
    s.algo_desc = "DFS tree with a probabilistic braid: each dead-end is removed with 50% probability. Some dead-ends remain; loops appear where dead-ends were carved.";
    s.algo_formula = "E = T + p*braid,  T = DFS_tree(V),  p = 50%";
    return s;
}
