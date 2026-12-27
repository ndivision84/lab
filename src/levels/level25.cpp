#include "level.h"

LevelSpec makeLevel25() {
    LevelSpec s;
    s.id = 25;
    s.name = "Valhalla's Honored Path";
    s.intro_text = "Level 25 - Hunt-and-Kill. Random walk plus grid hunt.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x25252525u;
    s.wall_color = TextRenderer::BRIGHT_GREEN;
    s.player_color = TextRenderer::WHITE;
    s.algo = 14;
    s.algo_name = "Hunt-and-Kill";
    s.algo_desc = "Random walk carves corridors until it hits a dead-end. Then the grid is scanned (top-left to bottom-right) for an unvisited cell adjacent to the visited region, and the walk resumes from there.";
    s.algo_formula = "T = DFS_walk(V) + hunt(V)";
    s.series = 1;
    return s;
}
