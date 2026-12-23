#include "level.h"

LevelSpec makeLevel18() {
    LevelSpec s;
    s.id = 18;
    s.name = "Crystal Temple";
    s.intro_text = "Level 18 - Rooms + Corridors. Open halls in a Kruskal maze.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x18181818u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 8;
    s.algo_name = "Rooms + Corridors";
    s.algo_desc = "Kruskal maze with several open rectangular rooms as landmarks.";
    s.algo_formula = "E = Kruskal(V) + rooms(3x3..5x5)";
    return s;
}
