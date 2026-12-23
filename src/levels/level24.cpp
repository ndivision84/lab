#include "level.h"

LevelSpec makeLevel24() {
    LevelSpec s;
    s.id = 24;
    s.name = "Spectral Station";
    s.intro_text = "Level 24 - Binary Tree. Diagonal bias; north or west only.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x24242424u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 13;
    s.algo_name = "Binary Tree";
    s.algo_desc = "Each cell randomly opens either its north or west wall (with boundary cells forced). Produces a perfect maze with a strong diagonal bias: all corridors tend to flow toward the top-left corner.";
    s.algo_formula = "E = {(c,r): N or W open},  T = tree(V)";
    return s;
}
