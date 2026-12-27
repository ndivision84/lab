#include "level.h"

LevelSpec makeLevel23() {
    LevelSpec s;
    s.id = 23;
    s.name = "Veles's Slow River";
    s.intro_text = "Level 23 - Eller. Row-by-row union-find maze with no directional bias.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x23232323u;
    s.wall_color = TextRenderer::BRIGHT_RED;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 12;
    s.algo_name = "Eller's algorithm";
    s.algo_desc = "Row-by-row union-find maze. In each row, adjacent cells are merged left-to-right at random. Then each equivalence class in the row must connect downward at least once. The last row merges all remaining classes. No directional bias.";
    s.algo_formula = "E = row-by-row union-find,  T = tree(V)";
    s.series = 2;
    return s;
}
