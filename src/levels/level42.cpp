#include "level.h"

LevelSpec makeLevel42() {
    LevelSpec s;
    s.id = 42;
    s.name = "Forgotten Labyrinth";
    s.intro_text = "Level 42 - Aldous-Broder. Random-walk spanning tree in lost passages.";
    s.intro_art = "  ,---.\n  |   |\n  |   |\n  '---'";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x42424242u;
    s.wall_color = TextRenderer::DARK_GRAY;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 5;
    s.algo_name = "Aldous-Broder";
    s.algo_desc = "Random walk uniform spanning tree; natural organic shape.";
    s.algo_formula = "T = UST(V), T = walk(V)";
    return s;
}
