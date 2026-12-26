#include "level.h"

LevelSpec makeLevel56() {
    LevelSpec s;
    s.id = 56;
    s.name = "Mokosh's Even Threads";
    s.intro_text = "Level 19 - Wilson. Loop-erased random walk in a dim hall.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x56565656u;
    s.wall_color = TextRenderer::LIGHT_GRAY;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 6;
    s.algo_name = "Wilson";
    s.algo_desc = "Loop-erased random walk; perfectly uniform symmetric tree.";
    s.algo_formula = "T = UST(V), T = LERW(V)";
    return s;
}
