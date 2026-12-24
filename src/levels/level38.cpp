#include "level.h"

LevelSpec makeLevel38() {
    LevelSpec s;
    s.id = 38;
    s.name = "Clockwork Vault";
    s.intro_text = "Level 38 - Spiral (Theta-inspired). A single winding corridor in a brass vault.";
    s.intro_art = "  _____\n |     |\n |  *  |\n |_____|";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x38383838u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 18;
    s.algo_name = "Spiral (Theta-inspired)";
    s.algo_desc = "All cells are visited in spiral order; consecutive cells are carved as a single winding corridor. Random branches are then opened between adjacent non-consecutive cells to add choices.";
    s.algo_formula = "E = spiral_path(V) + K branches";
    return s;
}
