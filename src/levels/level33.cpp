#include "level.h"

LevelSpec makeLevel33() {
    LevelSpec s;
    s.id = 33;
    s.name = "Yarilo's Thunder Hunt";
    s.intro_text = "Level 33 - Hunt-and-Kill. Random walk and grid hunt in a sanctum of fire.";
    s.intro_art = "   /\\_/\\\n  ( o.o )\n   > ^ <";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x33333333u;
    s.wall_color = TextRenderer::BRIGHT_RED;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 14;
    s.algo_name = "Hunt-and-Kill";
    s.algo_desc = "Random walk carves corridors until it hits a dead-end. Then the grid is scanned (top-left to bottom-right) for an unvisited cell adjacent to the visited region, and the walk resumes from there.";
    s.algo_formula = "T = DFS_walk(V) + hunt(V)";
    s.series = 2;
    return s;
}
