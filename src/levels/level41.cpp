#include "level.h"

LevelSpec makeLevel41() {
    LevelSpec s;
    s.id = 41;
    s.name = "Hel's Frozen Rings";
    s.intro_text = "Level 41 - Concentric Rings. Nested rings with sparse radial doors.";
    s.intro_art = "   ___\n  /   \\\n  | o |\n  \\___/";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x41414141u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::WHITE;
    s.algo = 9;
    s.algo_name = "Concentric Rings";
    s.algo_desc = "Carve cells in nested rectangular rings. Each ring is connected to the next by a few random radial doors. Produces a distinctive 'move toward the center' structure.";
    s.algo_formula = "E = rings(V) + radial doors";
    s.series = 1;
    return s;
}
