#include "level.h"

LevelSpec makeLevel50() {
    LevelSpec s;
    s.id = 50;
    s.name = "Urd's Twin Springs";
    s.intro_text = "Level 50 - Multi-start Prim. Two fountains grow at once; their frontiers meet and merge.";
    s.intro_art = "  ()  ()\n  -------\n  ()  () ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x50505050u;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 29;
    s.algo_name = "Multi-start Prim";
    s.algo_desc = "Several seed cells grow frontiers simultaneously; islands merge into one spanning tree.";
    s.algo_formula = "E = MST(V) by multi-frontier Prim";
    return s;
}
