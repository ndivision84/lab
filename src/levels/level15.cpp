#include "level.h"

LevelSpec makeLevel15() {
    LevelSpec s;
    s.id = 15;
    s.name = "Molten Reactor";
    s.intro_text = "Level 15 - Sidewinder. Layered corridors of a burning reactor.";
    s.loops = 0;
    s.training = false;
    s.seed_base = 0x15151515u;
    s.wall_color = TextRenderer::BRIGHT_RED;
    s.player_color = TextRenderer::YELLOW;
    s.algo = 3;
    s.algo_name = "Sidewinder";
    s.algo_desc = "Row by row: in each row, carve east with some probability; otherwise close the current run and carve north at a random cell of the run. Top row always carves east. Produces layered horizontal corridors with sparse northern doors.";
    s.algo_formula = "E = span(V) by row runs + north connections";
    return s;
}
