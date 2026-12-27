#include "level.h"

LevelSpec makeLevel57() {
    LevelSpec s;
    s.id = 57;
    s.name = "Svarog's Forge Spiral";
    s.intro_text = "Level 57 - Spiral (Theta-inspired). One continuous spiral corridor with random branches.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x57575757u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 18;
    s.algo_name = "Spiral (Theta-inspired)";
    s.algo_desc = "All cells are visited in spiral order; consecutive cells are carved as a single winding corridor. Random branches are then opened between adjacent non-consecutive cells to add choices.";
    s.algo_formula = "E = spiral_path(V) + K branches";
    s.series = 2;
    return s;
}
