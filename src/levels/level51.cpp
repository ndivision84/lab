#include "level.h"

LevelSpec makeLevel51() {
    LevelSpec s;
    s.id = 51;
    s.name = "Buyan's Floating Isles";
    s.intro_text = "Level 51 - Archipelago. Islands of open space separated by narrow passages.";
    s.intro_art = "  ~~~  ~~~\n  ~~~  ~~~ ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x51515151u;
    s.wall_color = TextRenderer::BRIGHT_CYAN;
    s.player_color = TextRenderer::BRIGHT_MAGENTA;
    s.algo = 30;
    s.algo_name = "Archipelago / Islands";
    s.algo_desc = "The grid is partitioned into N islands via Manhattan Voronoi; each island is carved as an open blob (Manhattan radius <= R). Islands connected by narrow channels.";
    s.algo_formula = "E = islands(V) + channels + fix";
    s.series = 2;
    return s;
}
