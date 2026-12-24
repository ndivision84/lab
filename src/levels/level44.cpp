#include "level.h"

LevelSpec makeLevel44() {
    LevelSpec s;
    s.id = 44;
    s.name = "Sacred Sanctum";
    s.intro_text = "Level 09 - Wilson. Loop-erased random walk spanning tree.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x44444444u;
    s.wall_color = TextRenderer::LIGHT_GRAY;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 6;
    s.algo_name = "Wilson";
    s.algo_desc = "Loop-erased random walks from each unvisited cell into the growing tree. Produces a perfectly uniform, symmetric spanning tree with no directional bias.";
    s.algo_formula = "T = UST(V),  T = LERW(V)";
    return s;
}
