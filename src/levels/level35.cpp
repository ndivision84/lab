#include "level.h"

LevelSpec makeLevel35() {
    LevelSpec s;
    s.id = 35;
    s.name = "Spectral Chamber";
    s.intro_text = "Level 35 - Fractal Subdivision. Sierpinski-like pattern inside the chamber.";
    s.intro_art = "   /\\\n  /  \\\n /____\\";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x35353535u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::WHITE;
    s.algo = 17;
    s.algo_name = "Fractal (Sierpinski-style) Subdivision";
    s.algo_desc = "Recursive subdivision with deterministic midpoints and one door per wall. Small regions become open rooms. Produces a fractal, Sierpinski-like pattern.";
    s.algo_formula = "E = fractal_subdivide(rect),  one door per wall";
    return s;
}
