#include "level.h"

LevelSpec makeLevel20() {
    LevelSpec s;
    s.id = 20;
    s.name = "Svetovid's Ringed Gate";
    s.intro_text = "Level 20 - Concentric Rings. Nested rectangular rings with sparse radial doors.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x20202020u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::WHITE;
    s.algo = 9;
    s.algo_name = "Concentric Rings";
    s.algo_desc = "Nested rectangular rings; each ring is connected to the next by a few random radial doors. A recognizable 'move toward the center' structure.";
    s.algo_formula = "E = rings(V) + radial doors";
    return s;
}
