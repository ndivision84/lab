#include "level.h"

LevelSpec makeLevel28() {
    LevelSpec s;
    s.id = 28;
    s.name = "Sierpinski Vault";
    s.intro_text = "Level 28 - Fractal Subdivision. Deterministic midpoints, one door per wall, rooms at leaves.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x28282828u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::WHITE;
    s.algo = 17;
    s.algo_name = "Fractal (Sierpinski-style) Subdivision";
    s.algo_desc = "Recursive subdivision with deterministic midpoints and one door per wall. Small regions become open rooms. Produces a fractal, Sierpinski-like pattern.";
    s.algo_formula = "E = fractal_subdivide(rect),  one door per wall";
    return s;
}
