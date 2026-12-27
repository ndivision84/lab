#include "level.h"

LevelSpec makeLevel12() {
    LevelSpec s;
    s.id = 12;
    s.name = "Svetovid's Four Rings";
    s.intro_text = "Level 12 - Concentric Rings. Nested rectangular rings with sparse radial doors.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x12121212u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 9;
    s.algo_name = "Concentric Rings";
    s.algo_desc = "Carve cells in nested rectangular rings. Each ring is connected to the next by a few random radial doors. Produces a distinctive 'move toward the center' structure.";
    s.algo_formula = "E = rings(V) + radial doors";
    s.series = 2;
    return s;
}
