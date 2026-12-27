#include "level.h"

LevelSpec makeLevel38() {
    LevelSpec s;
    s.id = 38;
    s.name = "Perun's Iron Pyramid";
    s.intro_text = "Level 38 - Pyramid. Binary Tree clipped to a triangle.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x38383838u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 13;
    s.algo_name = "Binary Tree";
    s.algo_desc = "Each cell randomly opens either its north or west wall (with boundary cells forced). Produces a perfect maze with a strong diagonal bias: all corridors tend to flow toward the top-left corner.";
    s.algo_formula = "E = {(c,r): N or W open},  T = tree(V)";
    s.shape = 4;
    return s;
}
