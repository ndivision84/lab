#include "level.h"
#include <string>

LevelSpec makeLevel(int id) {
    if (id == 1) return makeLevel01();

    LevelSpec s;
    s.id = id;
    s.name = "Sector " + std::to_string(id);
    s.intro_text = "Stub: generated sector " + std::to_string(id);
    s.intro_art = "";
    s.loops = 2;
    s.training = false;
    s.seed_base = 0xCAFEBABEu;
    return s;
}
