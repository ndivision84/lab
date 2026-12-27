#include "level.h"

LevelSpec makeLevel28() {
    LevelSpec s;
    s.id = 28;
    s.name = "Freyja's Starry Crown";
    s.intro_text = "Level 28 - Star. Multi-start Prim with 5 seeds at the star points.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x28282828u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 29;
    s.algo_name = "Multi-start Prim";
    s.algo_desc = "Randomized Prim but with K seed cells instead of one. All K frontiers expand simultaneously and merge. Produces visibly different growth than single-seed Prim.";
    s.algo_formula = "E = MST(V) by multi-frontier Prim";
    s.shape = 6;
    s.n_seeds = 5;
    s.seed_c[0] = 39; s.seed_r[0] = 3;
    s.seed_c[1] = 55; s.seed_r[1] = 17;
    s.seed_c[2] = 49; s.seed_r[2] = 25;
    s.seed_c[3] = 29; s.seed_r[3] = 25;
    s.seed_c[4] = 21; s.seed_r[4] = 17;
    s.series = 1;
    return s;
}
