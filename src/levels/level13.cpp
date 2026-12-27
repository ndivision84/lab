#include "level.h"

LevelSpec makeLevel13() {
    LevelSpec s;
    s.id = 13;
    s.name = "Crystal Spire";
    s.intro_text = "Level 13 - Recursive Subdivision. Walls split the rectangle, one door per wall.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x13131313u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 10;
    s.algo_name = "Recursive Subdivision";
    s.algo_desc = "Recursively split a rectangle with a wall, leaving one door per wall. Choice of axis follows the longer side. Produces a hierarchical fractal-like maze.";
    s.algo_formula = "E = subdivide(rect) with one door per wall";
    return s;
}
