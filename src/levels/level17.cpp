#include "level.h"

LevelSpec makeLevel17() {
    LevelSpec s;
    s.id = 17;
    s.name = "Dazhbog's Sunlit Ellipse";
    s.intro_text = "Level 17 - Ellipse. Circular Theta clipped to a true ellipse.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x17171717u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 25;
    s.algo_name = "Circular Theta (spiral doors)";
    s.algo_desc = "Concentric rectangular rings, each connected to the next by a SINGLE door. The door's side rotates (north, east, south, west) as rings go inward. Produces a spiral-like door flow.";
    s.algo_formula = "E = rings(V) + spiral doors";
    s.shape = 2;
    s.series = 2;
    return s;
}
