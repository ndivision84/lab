#include "level.h"

LevelSpec makeLevel58() {
    LevelSpec s;
    s.id = 58;
    s.name = "Interwoven Temple";
    s.intro_text = "Level 39 - Weave. Crossings where you must continue straight (no turn).";
    s.intro_art = "  +---+\n  |   |\n  +---+";
    s.loops = 2;
    s.training = false;
    s.seed_base = 0x58585858u;
    s.wall_color = TextRenderer::BRIGHT_MAGENTA;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 19;
    s.algo_name = "Weave";
    s.algo_desc = "Kruskal tree with loops, plus several 4-way crossing cells marked '+'. At a crossing you can only go straight or reverse; turning is forbidden. Bridges cross over each other.";
    s.algo_formula = "E = T + R_K + weave crossings,  T = Kruskal(V)";
    return s;
}
