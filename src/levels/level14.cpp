#include "level.h"

LevelSpec makeLevel14() {
    LevelSpec s;
    s.id = 14;
    s.name = "Zmey's Hollow Caverns";
    s.intro_text = "Level 14 - Cellular Automata. Organic caves grown by a 4-5 rule.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x14141414u;
    s.wall_color = TextRenderer::BROWN;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 11;
    s.algo_name = "Cellular Automata Caves";
    s.algo_desc = "Random initial grid of walls, then several cellular-automata iterations (4-5 rule) to grow organic caves. Connectivity is fixed afterwards via flood-fill + connecting passages.";
    s.algo_formula = "CA rule 4-5, 5 iterations, connectivity fix";
    s.series = 2;
    return s;
}
