#include "level.h"

LevelSpec makeLevel90() {
    LevelSpec s;
    s.id = 90;
    s.name = "Isis's Woven Carpet";
    s.intro_text = "Level 90 - Fractal Holes. Fractal subdivision clipped to a Sierpinski-like carpet.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x90909090u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::WHITE;
    s.algo = 17;
    s.algo_name = "Fractal (Sierpinski-style) Subdivision";
    s.algo_desc = "Recursive subdivision with deterministic midpoints and one door per wall. Small regions become open rooms. Produces a fractal, Sierpinski-like pattern.";
    s.algo_formula = "E = fractal_subdivide(rect),  one door per wall";
    s.shape = 11;
    s.series = 3;
    return s;
}
