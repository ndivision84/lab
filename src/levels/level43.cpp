#include "level.h"

LevelSpec makeLevel43() {
    LevelSpec s;
    s.id = 43;
    s.name = "Veles's Dark Vault";
    s.intro_text = "Level 43 - Randomized Kruskal. Shuffled walls joined by union-find.";
    s.intro_art = "  _/\\_\n (    )\n  \\__/";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x43434343u;
    s.wall_color = TextRenderer::DARK_GRAY;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 2;
    s.algo_name = "Randomized Kruskal";
    s.algo_desc = "Shuffle all internal walls. Then join two cells by removing a wall only if they belong to different union-find sets. Produces a noise-like perfect maze with uniform texture and no directional bias.";
    s.algo_formula = "E = MST(V) by union-find on shuffled walls";
    s.series = 2;
    return s;
}
