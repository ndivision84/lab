#include "level.h"

LevelSpec makeLevel38() {
    LevelSpec s;
    s.id = 38;
    s.name = "Perun's Iron Pyramid";
    s.intro_text = "Level 38 - Pyramid. Sidewinder clipped to a triangle.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x38383838u;
    s.wall_color = TextRenderer::YELLOW;
    s.player_color = TextRenderer::BRIGHT_CYAN;
    s.algo = 3;
    s.algo_name = "Sidewinder";
    s.algo_desc = "Row by row: in each row, carve east with some probability; otherwise close the current run and carve north at a random cell of the run. Top row always carves east. Produces layered horizontal corridors with sparse northern doors.";
    s.algo_formula = "E = span(V) by row runs + north connections";
    s.shape = 4;
    s.series = 2;
    return s;
}
