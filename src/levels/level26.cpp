#include "level.h"

LevelSpec makeLevel26() {
    LevelSpec s;
    s.id = 26;
    s.name = "Cursed Corridors";
    s.intro_text = "Level 26 - Partial Braid. Some dead-ends remain, some become loops.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x26262626u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 15;
    s.algo_name = "Partial Braid";
    s.algo_desc = "DFS tree with a probabilistic braid: each dead-end is removed with 50% probability. Some dead-ends remain; loops appear where dead-ends were carved.";
    s.algo_formula = "E = T + p*braid,  T = DFS_tree(V),  p = 50%";
    return s;
}
