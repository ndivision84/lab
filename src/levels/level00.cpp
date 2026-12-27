#include "level.h"

LevelSpec makeLevel00() {
    LevelSpec s;
    s.id = 0;
    s.name = "Training";
    s.intro_text = "Stub: training level. Find the key and reach the exit.";
    s.intro_art = "STUB ART: level01";
    s.loops = 0;
    s.training = true;
    s.seed_base = 0xCAFEBABEu;
    s.algo = 0;
    s.algo_name = "Recursive Backtracking (DFS)";
    s.algo_desc = "Depth-first search with a stack. Produces a perfect maze with a single unique path between any two cells. K random extra walls may be removed afterwards to add loops and shortcuts (K=0 gives a perfect maze).";
    s.algo_formula = "E = T + R_K,  T = DFS_tree(V),  |R_K| = K";
    return s;
}
