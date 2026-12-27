#include "level.h"

LevelSpec makeLevel48() {
    LevelSpec s;
    s.id = 48;
    s.name = "Kupala's Golden Ring";
    s.intro_text = "Level 48 - Ring. Circular Theta clipped to a frame with a central hole.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x48484848u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 25;
    s.algo_name = "Circular Theta (spiral doors)";
    s.algo_desc = "Concentric rectangular rings, each connected to the next by a SINGLE door. The door's side rotates (north, east, south, west) as rings go inward. Produces a spiral-like door flow.";
    s.algo_formula = "E = rings(V) + spiral doors";
    s.shape = 3;
    s.series = 2;
    return s;
}
