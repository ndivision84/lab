#include "level.h"

LevelSpec makeLevel21() {
    LevelSpec s;
    s.id = 21;
    s.name = "Mirror Hall";
    s.intro_text = "Level 21 - Recursive Subdivision. Walls split the rectangle, one door per wall.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x21212121u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 10;
    s.algo_name = "Recursive Subdivision";
    s.algo_desc = "Recursively split a rectangle with a wall, leaving one door per wall. Choice of axis follows the longer side. Produces a hierarchical fractal-like maze.";
    s.algo_formula = "E = subdivide(rect) with one door per wall";
    return s;
}
