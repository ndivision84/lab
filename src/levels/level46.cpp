#include "level.h"

LevelSpec makeLevel46() {
    LevelSpec s;
    s.id = 46;
    s.name = "Tyr's Broken Oath";
    s.intro_text = "Level 46 - Growing Tree (mixed). A prismatic nexus where paths fork in both directions.";
    s.intro_art = "  /\\\n /  \\\n \\  /\n  \\/ ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x46464646u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 23;
    s.algo_name = "Growing Tree (mixed)";
    s.algo_desc = "Growing Tree with 50/50 choice between oldest (index 0) and latest (last) active cell. Hybrid between BFS wave and DFS dive - varied branch depth.";
    s.algo_formula = "E = T(V), T = growing tree (mixed pick)";
    s.series = 1;
    return s;
}
