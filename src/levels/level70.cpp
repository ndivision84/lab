#include "level.h"

LevelSpec makeLevel70() {
    LevelSpec s;
    s.id = 70;
    s.name = "Hathor's Honeycomb";
    s.intro_text = "Level 70 - Hexagon. Voronoi rooms clipped to a hexagon silhouette.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x70707070u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 20;
    s.algo_name = "Voronoi rooms + doors";
    s.algo_desc = "Coarse cells are assigned to the nearest random seed (Manhattan Voronoi). Each region is carved as an open room; rooms are connected by doors from a Kruskal MST on the region adjacency graph.";
    s.algo_formula = "E = regions(Voronoi) + MST(regions)";
    s.shape = 9;
    s.series = 3;
    return s;
}
