#include "level.h"

LevelSpec makeLevel54() {
    LevelSpec s;
    s.id = 54;
    s.name = "Heimdall's Glass Hour";
    s.intro_text = "Level 54 - Hourglass. Hunt-and-Kill clipped to an hourglass silhouette.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x54545454u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 14;
    s.algo_name = "Hunt-and-Kill";
    s.algo_desc = "Random walk carves corridors until it hits a dead-end. Then the grid is scanned (top-left to bottom-right) for an unvisited cell adjacent to the visited region, and the walk resumes from there.";
    s.algo_formula = "T = DFS_walk(V) + hunt(V)";
    s.shape = 7;
    s.series = 1;
    return s;
}
