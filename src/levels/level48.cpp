#include "level.h"

LevelSpec makeLevel48() {
    LevelSpec s;
    s.id = 48;
    s.name = "Mondrian Gallery";
    s.intro_text = "Level 48 - Mondrian. Rectangular panels of varying size, split with one door each.";
    s.intro_art = "  | | |\n  -----\n  | | | ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x48484848u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 27;
    s.algo_name = "Mondrian (Treemap)";
    s.algo_desc = "Recursive random (non-midpoint) splits with one door per wall; proportional rectangles.";
    s.algo_formula = "E = mondrian_split(rect) with one door per wall";
    return s;
}
