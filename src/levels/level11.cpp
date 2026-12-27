#include "level.h"

LevelSpec makeLevel11() {
    LevelSpec s;
    s.id = 11;
    s.name = "Thoth's Library of Echoes";
    s.intro_text = "Level 11 - Rooms + Corridors. A dungeon of open halls inside a maze.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x11111111u;
    s.wall_color = TextRenderer::BROWN;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 8;
    s.algo_name = "Rooms + Corridors";
    s.algo_desc = "Generate a Kruskal maze, then carve several rectangular rooms of 3x3 or 5x5 cells into the grid. Rooms serve as natural landmarks and create open areas inside the dense maze.";
    s.algo_formula = "E = Kruskal(V) + rooms(3x3..5x5)";
    s.series = 3;
    return s;
}
