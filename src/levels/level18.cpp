#include "level.h"

LevelSpec makeLevel18() {
    LevelSpec s;
    s.id = 18;
    s.name = "Crystal Temple";
    s.intro_text = "Level 18 - Symmetric Mirror. Left-right symmetric corridors in a crystal temple.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x18181818u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 28;
    s.algo_name = "Symmetric Mirror";
    s.algo_desc = "DFS on left half, mirrored to the right; axis of symmetry at midline.";
    s.algo_formula = "E = mirror(DFS_tree(V/2))";
    return s;
}
