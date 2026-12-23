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
    s.algo_desc = "Start from a cell, keep a frontier of walls, pick a random frontier wall and carve to an unvisited cell. Produces a bushy perfect maze.";
    s.algo_formula = "E = MST(V) by frontier expansion";
    return s;
}
