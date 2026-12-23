#include "level.h"

LevelSpec makeLevel03() {
    LevelSpec s;
    s.id = 3;
    s.name = "Cyber Station";
    s.intro_text = "Year 2150. Orbital station Nova. Hack five data cores, grab the access key, and reach the escape pod.";
    s.intro_art = "  /\\  /\\  \n /  \\/  \\ \n|  o  o  |\n \\______/ ";
    s.loops = 5;
    s.training = false;
    s.seed_base = 0xDEADBEEFu;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.key_color = TextRenderer::BRIGHT_CYAN;
    s.exit_color = TextRenderer::BRIGHT_MAGENTA;
    s.hint_floor = TextRenderer::BLUE;
    s.art_colors[0] = TextRenderer::BRIGHT_CYAN;
    s.art_colors[1] = TextRenderer::BRIGHT_GREEN;
    s.art_colors[2] = TextRenderer::YELLOW;
    s.art_colors[3] = TextRenderer::BRIGHT_MAGENTA;
    s.art_colors[4] = TextRenderer::WHITE;
    s.algo = 0;
    s.algo_name = "Recursive Backtracking (DFS)";
    s.algo_desc = "Depth-first search produces a spanning tree; 5 random walls are removed to add loops and shortcuts.";
    s.algo_formula = "E = T + R_5,  T = DFS_tree(V),  |R_5| = 5";
    return s;
}
