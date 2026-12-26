#include "level.h"

LevelSpec makeLevel07() {
    LevelSpec s;
    s.id = 7;
    s.name = "Yggdrasil's Growing Root";
    s.intro_text = "Level 07 - Growing Tree. Active-set growth with random pick.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x07070707u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 4;
    s.algo_name = "Growing Tree";
    s.algo_desc = "Maintain an active set of cells; pick a random active cell, carve to a random unvisited neighbor, add it to the set; drop cells with no unvisited neighbors.";
    s.algo_formula = "E = T(V), T = growing tree (random pick)";
    return s;
}
