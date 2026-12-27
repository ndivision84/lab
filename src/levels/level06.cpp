#include "level.h"

LevelSpec makeLevel06() {
    LevelSpec s;
    s.id = 6;
    s.name = "Iron Foundry";
    s.intro_text = "Level 06 - Sidewinder. Long horizontal runs with sparse northern doors.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x06060606u;
    s.wall_color = TextRenderer::BROWN;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 3;
    s.algo_name = "Sidewinder";
    s.algo_desc = "Row by row: in each row, carve east with some probability; otherwise close the current run and carve north at a random cell of the run. Top row always carves east. Produces layered horizontal corridors with sparse northern doors.";
    s.algo_formula = "E = span(V) by row runs + north connections";
    return s;
}
