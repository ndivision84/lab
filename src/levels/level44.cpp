#include "level.h"

LevelSpec makeLevel44() {
    LevelSpec s;
    s.id = 44;
    s.name = "Osiris's Sacred Sanctum";
    s.intro_text = "Level 44 - Wilson. Loop-erased random walk spanning tree.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x44444444u;
    s.wall_color = TextRenderer::LIGHT_GRAY;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 6;
    s.algo_name = "Wilson";
    s.algo_desc = "For each unvisited cell, run a loop-erased random walk until it hits the growing tree. Produces a perfectly uniform, symmetric spanning tree with no directional bias.";
    s.algo_formula = "T = UST(V),  T = LERW(V)";
    s.series = 3;
    return s;
}
