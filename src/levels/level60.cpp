#include "level.h"

LevelSpec makeLevel60() {
    LevelSpec s;
    s.id = 60;
    s.name = "Sekhmet's Iron Cross";
    s.intro_text = "Level 60 - Cross. Weave with a forced central 4-way bridge.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x60606060u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 19;
    s.algo_name = "Weave";
    s.algo_desc = "Kruskal tree with loops, plus several 4-way crossing cells marked '+'. At a crossing you must go straight or reverse - turning is forbidden. Bridges cross over each other.";
    s.algo_formula = "E = T + R_K + weave crossings,  T = Kruskal(V)";
    s.shape = 8;
    s.center_bridge = true;
    s.series = 3;
    return s;
}
