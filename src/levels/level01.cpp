#include "level.h"

LevelSpec makeLevel01() {
    LevelSpec s;
    s.id = 1;
    s.name = "Training";
    s.intro_text = "Stub: training level. Find the key and reach the exit.";
    s.intro_art = "STUB ART: level01";
    s.loops = 0;
    s.training = true;
    s.seed_base = 0xCAFEBABEu;
    s.algo = 0;
    s.algo_name = "Recursive Backtracking (DFS)";
    s.algo_desc = "Depth-first search with a stack. Produces a perfect maze with a single unique path between any two cells.";
    s.algo_formula = "E = T,  T = DFS_tree(V),  |E| = |V| - 1";
    return s;
}
