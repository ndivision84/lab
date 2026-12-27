#include "level.h"

LevelSpec makeLevel30() {
    LevelSpec s;
    s.id = 30;
    s.name = "Bifrost's Weaving Path";
    s.intro_text = "Level 30 - Weave. Crossings where you must continue straight (no turn).";
    s.loops = 2;
    s.training = false;
    s.seed_base = 0x30303030u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 19;
    s.algo_name = "Weave";
    s.algo_desc = "Kruskal tree with loops, plus several 4-way crossing cells marked '+'. At a crossing you must go straight or reverse - turning is forbidden. Bridges cross over each other.";
    s.algo_formula = "E = T + R_K + weave crossings,  T = Kruskal(V)";
    s.series = 1;
    return s;
}
