#include "level.h"

LevelSpec makeLevel45() {
    LevelSpec s;
    s.id = 45;
    s.name = "Njord's Slow Tide";
    s.intro_text = "Level 45 - Growing Tree (oldest). A slow wave of corridors across a timeless gallery.";
    s.intro_art = "  .--.\n  |  |\n  '--' ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x45454545u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 22;
    s.algo_name = "Growing Tree (oldest)";
    s.algo_desc = "Active-set growth, always pick the oldest cell; BFS-like wave.";
    s.algo_formula = "E = T(V), T = growing tree (oldest pick)";
    return s;
}
