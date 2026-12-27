#include "level.h"
#include <string>

LevelSpec makeLevel(int id) {
    if (id == 0) return makeLevel00();
    if (id == 1) return makeLevel01();
    if (id == 2) return makeLevel02();
    if (id == 3) return makeLevel03();
    if (id == 4) return makeLevel04();
    if (id == 5) return makeLevel05();
    if (id == 6) return makeLevel06();
    if (id == 7) return makeLevel07();
    if (id == 8) return makeLevel08();
    if (id == 10) return makeLevel10();
    if (id == 11) return makeLevel11();
    if (id == 12) return makeLevel12();
    if (id == 13) return makeLevel13();
    if (id == 14) return makeLevel14();
    if (id == 15) return makeLevel15();
    if (id == 16) return makeLevel16();
    if (id == 17) return makeLevel17();
    if (id == 18) return makeLevel18();
    if (id == 20) return makeLevel20();
    if (id == 21) return makeLevel21();
    if (id == 22) return makeLevel22();
    if (id == 23) return makeLevel23();
    if (id == 24) return makeLevel24();
    if (id == 25) return makeLevel25();
    if (id == 26) return makeLevel26();
    if (id == 27) return makeLevel27();
    if (id == 28) return makeLevel28();
    if (id == 30) return makeLevel30();
    if (id == 31) return makeLevel31();
    if (id == 32) return makeLevel32();
    if (id == 33) return makeLevel33();
    if (id == 34) return makeLevel34();
    if (id == 35) return makeLevel35();
    if (id == 36) return makeLevel36();
    if (id == 37) return makeLevel37();
    if (id == 38) return makeLevel38();
    if (id == 40) return makeLevel40();
    if (id == 41) return makeLevel41();
    if (id == 42) return makeLevel42();
    if (id == 43) return makeLevel43();
    if (id == 44) return makeLevel44();
    if (id == 56) return makeLevel56();
    if (id == 57) return makeLevel57();
    if (id == 58) return makeLevel58();
    if (id == 45) return makeLevel45();
    if (id == 46) return makeLevel46();
    if (id == 47) return makeLevel47();
    if (id == 48) return makeLevel48();
    if (id == 50) return makeLevel50();
    if (id == 51) return makeLevel51();
    if (id == 52) return makeLevel52();
    if (id == 53) return makeLevel53();
    if (id == 55) return makeLevel55();

        if (id == 98) return makeLevel98();
    if (id == 54) return makeLevel54();
    if (id == 60) return makeLevel60();
    if (id == 70) return makeLevel70();
    if (id == 80) return makeLevel80();
    if (id == 90) return makeLevel90();
    return makeLevelStub(id);
}
