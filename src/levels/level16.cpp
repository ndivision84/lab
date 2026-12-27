#include "level.h"

LevelSpec makeLevel16() {
    LevelSpec s;
    s.id = 16;
    s.name = "Haunted Catacombs";
    s.intro_text = "Level 16 - Aldous-Broder. Random-walk spanning tree in dark passages.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x16161616u;
    s.wall_color = TextRenderer::DARK_GRAY;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 5;
    s.algo_name = "Aldous-Broder";
    s.algo_desc = "Random walk over the grid. When a cell is first visited, the edge from the previous cell is added to the tree. Produces a natural, organic uniform spanning tree without directional bias.";
    s.algo_formula = "T = UST(V),  T = walk(V)";
    return s;
}
