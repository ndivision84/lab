#include "level.h"

LevelSpec makeLevel36() {
    LevelSpec s;
    s.id = 36;
    s.name = "Silent Observatory";
    s.intro_text = "Level 36 - Eller. Row-by-row union-find in a quiet observatory.";
    s.intro_art = "  .---.\n /     \\\n|  o o  |\n \\_____/";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x36363636u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 12;
    s.algo_name = "Eller's algorithm";
    s.algo_desc = "Row-by-row union-find maze. In each row, adjacent cells are merged left-to-right at random. Then each equivalence class in the row must connect downward at least once. The last row merges all remaining classes. No directional bias.";
    s.algo_formula = "E = row-by-row union-find,  T = tree(V)";
    return s;
}
