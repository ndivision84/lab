#include "level.h"

LevelSpec makeLevel31() {
    LevelSpec s;
    s.id = 31;
    s.name = "Alatyr's Broken Lands";
    s.intro_text = "Level 31 - Voronoi rooms. Blobs connected by narrow doors.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x31313131u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 20;
    s.algo_name = "Voronoi rooms + doors";
    s.algo_desc = "Coarse cells are assigned to the nearest random seed (Manhattan Voronoi). Each region is carved as an open room; rooms are connected by doors from a Kruskal MST on the region adjacency graph.";
    s.algo_formula = "E = regions(Voronoi) + MST(regions)";
    s.series = 2;
    return s;
}
