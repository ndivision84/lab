#include "level.h"

LevelSpec makeLevel18() {
    LevelSpec s;
    s.id = 18;
    s.name = "Anubis's Crystal Temple";
    s.intro_text = "Level 18 - Symmetric Mirror. Left-right symmetric corridors in a crystal temple.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x18181818u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 28;
    s.algo_name = "Symmetric Mirror";
    s.algo_desc = "DFS spanning tree on the LEFT HALF of the grid, then mirrored to the right. Full left-right symmetry around the midline. Fewer unique cells, but visually striking.";
    s.algo_formula = "E = mirror(DFS_tree(V/2))";
    s.series = 3;
    return s;
}
