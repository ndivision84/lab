#include "level.h"

LevelSpec makeLevel01() {
    LevelSpec s;
    s.id = 1;
    s.name = "Odin's Diamond Crown";
    s.intro_text = "Level 01 - Diamond. Symmetric Mirror clipped to a diamond silhouette.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x01010101u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 28;
    s.algo_name = "Symmetric Mirror";
    s.algo_desc = "DFS spanning tree on the LEFT HALF of the grid, then mirrored to the right. Full left-right symmetry around the midline. Fewer unique cells, but visually striking.";
    s.algo_formula = "E = mirror(DFS_tree(V/2))";
    s.shape = 1;
    s.series = 1;
    return s;
}
