#include "level.h"
#include <string>

LevelSpec makeLevel(int id) {
    if (id == 1) return makeLevel01();
    if (id == 2) return makeLevel02();
    if (id == 3) return makeLevel03();
    if (id == 55) return makeLevel55();

        return makeLevelStub(id);
}
