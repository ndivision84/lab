#include "level.h"

LevelSpec makeLevel37() {
    LevelSpec s;
    s.id = 37;
    s.name = "Stribog's Tilted Winds";
    s.intro_text = "Level 37 - Binary Tree. A diagonal flow of green corridors.";
    s.intro_art = "  /\\/\\\n /    \\\n|  <>  |\n \\____/";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x37373737u;
    s.wall_color = TextRenderer::BRIGHT_GREEN;
    s.player_color = TextRenderer::WHITE;
    s.algo = 13;
    s.algo_name = "Binary Tree";
    s.algo_desc = "Each cell randomly opens either its north or west wall (boundary cells forced). Produces a perfect maze with a strong diagonal bias - all corridors tend to flow toward the top-left corner.";
    s.algo_formula = "E = {(c,r): N or W open},  T = tree(V)";
    s.series = 2;
    return s;
}
