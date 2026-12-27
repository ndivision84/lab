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
    s.algo_desc = "Random walk over the grid. When a cell is first visited, the edge from the previous cell is added to the tree. Produces a natural, organic uniform spanning tree without directional bias.";
    s.algo_formula = "T = UST(V),  T = walk(V)";
    return s;
}
