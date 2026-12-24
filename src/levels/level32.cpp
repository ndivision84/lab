#include "level.h"

LevelSpec makeLevel32() {
    LevelSpec s;
    s.id = 32;
    s.name = "Forgotten Harbor";
    s.intro_text = "Level 32 - Weighted Kruskal. Value noise shapes long corridors in a lost harbor.";
    s.intro_art = "   ~~~~~\n  /|_|_|\\\n  |     |\n  |_____|";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x32323232u;
    s.wall_color = TextRenderer::BLUE;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 16;
    s.algo_name = "Weighted / Noisy Kruskal";
    s.algo_desc = "Kruskal with edge weights from smooth value noise. Walls in high-noise zones are carved first, producing long corridors there and dense areas elsewhere.";
    s.algo_formula = "E = MST_w(V),  w = value_noise(c,r)";
    return s;
}
