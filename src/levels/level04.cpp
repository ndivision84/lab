#include "level.h"

LevelSpec makeLevel04() {
    LevelSpec s;
    s.id = 4;
    s.name = "Frozen Garden";
    s.intro_text = "Level 04 - Randomized Prim. A perfect maze with a bushy frontier.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x04040404u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.algo = 1;
    s.algo_name = "Randomized Prim";
    s.algo_desc = "Start from a seed cell and maintain a frontier of walls. Repeatedly pick a random frontier wall and carve it if it leads to an unvisited cell, adding the new cell's walls to the frontier. Produces a bushy perfect maze with many short dead-ends.";
    s.algo_formula = "E = MST(V) by frontier expansion";
    return s;
}
