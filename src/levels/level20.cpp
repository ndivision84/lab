#include "level.h"

LevelSpec makeLevel20() {
    LevelSpec s;
    s.id = 20;
    s.name = "Ra's Ringed Gate";
    s.intro_text = "Level 20 - Concentric Rings. Nested rectangular rings with sparse radial doors.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x20202020u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::WHITE;
    s.algo = 9;
    s.algo_name = "Concentric Rings";
    s.algo_desc = "Carve cells in nested rectangular rings. Each ring is connected to the next by a few random radial doors. Produces a distinctive 'move toward the center' structure.";
    s.algo_formula = "E = rings(V) + radial doors";
    s.series = 3;
    return s;
}
