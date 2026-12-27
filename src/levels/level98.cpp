#include "level.h"

LevelSpec makeLevel98() {
    LevelSpec s;
    s.id = 98;
    s.name = "Ragnarok's Burning Heart";
    s.intro_text = "Level 98 - Heart. Symmetric Mirror clipped to a heart silhouette.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x98989898u;
    s.wall_color = TextRenderer::BRIGHT_RED;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 28;
    s.algo_name = "Symmetric Mirror";
    s.algo_desc = "DFS spanning tree on the LEFT HALF of the grid, then mirrored to the right. Full left-right symmetry around the midline. Fewer unique cells, but visually striking.";
    s.algo_formula = "E = mirror(DFS_tree(V/2))";
    s.shape = 5;
    s.series = 1;
    return s;
}
