#include "level.h"

LevelSpec makeLevel27() {
    LevelSpec s;
    s.id = 27;
    s.name = "Fenrir's Broken Chain";
    s.intro_text = "Level 27 - Weighted Kruskal. Value noise shapes long corridors and dense zones.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x27272727u;
    s.wall_color = TextRenderer::BLUE;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 16;
    s.algo_name = "Weighted / Noisy Kruskal";
    s.algo_desc = "Kruskal with edge weights from smooth value noise. Walls in high-noise zones are carved first, producing long corridors there and dense areas elsewhere.";
    s.algo_formula = "E = MST_w(V),  w = value_noise(c,r)";
    s.series = 1;
    return s;
}
