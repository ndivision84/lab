#include "level.h"

LevelSpec makeLevel22() {
    LevelSpec s;
    s.id = 22;
    s.name = "Hidden Caverns";
    s.intro_text = "Level 22 - Cellular Automata. Organic caves grown by a 4-5 rule.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x22222222u;
    s.wall_color = TextRenderer::DARK_GRAY;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 11;
    s.algo_name = "Cellular Automata Caves";
    s.algo_desc = "Random initial grid of walls, then several cellular-automata iterations (4-5 rule) to grow organic caves. Connectivity is fixed afterwards via flood-fill + connecting passages.";
    s.algo_formula = "CA rule 4-5, 5 iterations, connectivity fix";
    return s;
}
