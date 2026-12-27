#include "level.h"

LevelSpec makeLevel03() {
    LevelSpec s;
    s.id = 3;
    s.name = "Perun's Iron Comb";
    s.intro_text = "Year 2150. Orbital station Nova. Hack five data cores, grab the access key, and reach the escape pod.";
    s.intro_art = "  /\\  /\\  \n /  \\/  \\ \n|  o  o  |\n \\______/ ";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0xDEADBEEFu;
    s.wall_color = TextRenderer::BRIGHT_BLUE;
    s.player_color = TextRenderer::BRIGHT_GREEN;
    s.key_color = TextRenderer::BRIGHT_CYAN;
    s.exit_color = TextRenderer::BRIGHT_MAGENTA;
    s.hint_floor = TextRenderer::BLUE;
    s.art_colors[0] = TextRenderer::BRIGHT_CYAN;
    s.art_colors[1] = TextRenderer::BRIGHT_GREEN;
    s.art_colors[2] = TextRenderer::YELLOW;
    s.art_colors[3] = TextRenderer::BRIGHT_MAGENTA;
    s.art_colors[4] = TextRenderer::WHITE;
    s.algo = 24;
    s.algo_name = "Comb";
    s.algo_desc = "Every row is carved as a long horizontal corridor. Sparse vertical doors connect adjacent rows at random columns. Looks like a comb: parallel corridors with rare cross-passages.";
    s.algo_formula = "E = corridors(V) + K vertical doors";
    s.series = 2;
    return s;
}
