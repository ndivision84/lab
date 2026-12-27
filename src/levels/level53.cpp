#include "level.h"

LevelSpec makeLevel53() {
    LevelSpec s;
    s.id = 53;
    s.name = "Bridged Tangles";
    s.intro_text = "Level 53 - Bridged Braid. No dead-ends; '+' bridges where you must go straight.";
    s.intro_art = "  X==X\n  X==X ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x53535353u;
    s.wall_color = TextRenderer::BRIGHT_RED;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 32;
    s.algo_name = "Bridged Braid";
    s.algo_desc = "Braid (dead-end removal) plus weave bridges: some cells become 4-way '+' crossings where you must go straight (cannot turn). Combines no-dead-ends freedom with bridge puzzles.";
    s.algo_formula = "E = T + braid + bridge crossings";
    return s;
}
