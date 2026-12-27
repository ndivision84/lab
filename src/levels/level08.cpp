#include "level.h"

LevelSpec makeLevel08() {
    LevelSpec s;
    s.id = 8;
    s.name = "Abyssal Trench";
    s.intro_text = "Level 08 - Aldous-Broder. Uniform spanning tree by random walk.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x08080808u;
    s.wall_color = TextRenderer::BLUE;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 5;
    s.algo_name = "Aldous-Broder";
    s.algo_desc = "Random walk over the grid. When a cell is first visited, the edge from the previous cell is added to the tree. Produces a natural, organic uniform spanning tree without directional bias.";
    s.algo_formula = "T = UST(V),  T = walk(V)";
    return s;
}
