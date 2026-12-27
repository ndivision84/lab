#include "level.h"

LevelSpec makeLevel47() {
    LevelSpec s;
    s.id = 47;
    s.name = "Jormungandr's Coiled Path";
    s.intro_text = "Level 47 - Serpentine. A winding serpent of long corridors with rare cross-connections.";
    s.intro_art = "  ~ ~\n  ~~~\n  ~ ~ ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x47474747u;
    s.wall_color = TextRenderer::BRIGHT_GREEN;
    s.player_color = TextRenderer::WHITE;
    s.algo = 26;
    s.algo_name = "Serpentine (zigzag)";
    s.algo_desc = "A single boustrophedon (zigzag) corridor: rows carved left-to-right, then right-to-left, connected at the ends. K random cross doors add shortcuts.";
    s.algo_formula = "E = zigzag(V) + K cross doors";
    s.series = 1;
    return s;
}
