#include "level.h"

LevelSpec makeLevel80() {
    LevelSpec s;
    s.id = 80;
    s.name = "Bastet's Spiral Band";
    s.intro_text = "Level 80 - Spiral Band. Spiral corridors clipped to an annular band.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x80808080u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 18;
    s.algo_name = "Spiral (Theta-inspired)";
    s.algo_desc = "All cells are visited in spiral order; consecutive cells are carved as a single winding corridor. Random branches are then opened between adjacent non-consecutive cells to add choices.";
    s.algo_formula = "E = spiral_path(V) + K branches";
    s.shape = 10;
    s.series = 3;
    return s;
}
