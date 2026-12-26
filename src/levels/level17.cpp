#include "level.h"

LevelSpec makeLevel17() {
    LevelSpec s;
    s.id = 17;
    s.name = "Freyja's Spiral Hall";
    s.intro_text = "Level 17 - Circular Theta. Nested rings with rotating doors in a green observatory.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x17171717u;
    s.wall_color = TextRenderer::BRIGHT_GREEN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 25;
    s.algo_name = "Circular Theta (spiral doors)";
    s.algo_desc = "Concentric rectangular rings with a single rotating door per ring; spiral-like flow.";
    s.algo_formula = "E = rings(V) + spiral doors";
    return s;
}
