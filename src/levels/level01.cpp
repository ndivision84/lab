#include "level.h"

LevelSpec makeLevel01() {
    LevelSpec s;
    s.id = 1;
    s.name = "Training";
    s.intro_text = "Stub: training level. Find the key and reach the exit.";
    s.intro_art = "STUB ART: level01";
    s.loops = 0;
    s.training = true;
    s.seed_base = 0xCAFEBABEu;
    return s;
}
