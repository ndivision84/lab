#include "level.h"

LevelSpec makeLevel52() {
    LevelSpec s;
    s.id = 52;
    s.name = "Horus's Stone Chambers";
    s.intro_text = "Level 52 - Chambered Tree. A regular grid of 3x3 chambers, linked into a single tree.";
    s.intro_art = "  [][]\n  [][] ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x52525252u;
    s.wall_color = TextRenderer::BROWN;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 31;
    s.algo_name = "Chambered Tree";
    s.algo_desc = "Fixed grid of chambers (3x3 cells each, spaced by 8). Chambers are open areas; L-shaped corridors connect them in a Prim spanning tree. Big open rooms + winding corridors.";
    s.algo_formula = "E = chambers + Prim(spanning tree)";
    s.series = 3;
    return s;
}
