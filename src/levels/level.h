#pragma once
#include "../text_renderer.h"
#include <cstdint>
#include <string>

struct LevelSpec {
    int         id = 1;
    std::string name = "Training";
    std::string intro_text;
    std::string intro_art;
    int         loops = 0;
    bool        training = false;
    bool        stub = false;
    bool        final = false;
    bool        reserved = false;
    int         shape = 0;
    int         series = 0;
    int         n_seeds = 0;
    int         seed_c[8] = {};
    int         seed_r[8] = {};
    bool        center_bridge = false;
    int         algo = 0;
    std::string algo_name = "Recursive Backtracking (DFS)";
    std::string algo_desc = "Depth-first search + K random loops.";
    std::string algo_formula = "E = DFS_tree(V) + R_K";
    uint32_t    seed_base = 0xCAFEBABEu;

    uint8_t wall_color   = TextRenderer::DARK_GRAY;
    uint8_t player_color = TextRenderer::BRIGHT_GREEN;
    uint8_t key_color    = TextRenderer::YELLOW;
    uint8_t exit_color   = TextRenderer::BRIGHT_GREEN;
    uint8_t hint_floor   = TextRenderer::BLUE;
    uint8_t art_colors[5] = {
        TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::YELLOW,
        TextRenderer::BRIGHT_CYAN,
        TextRenderer::BRIGHT_RED,
        TextRenderer::BRIGHT_GREEN
    };
};

LevelSpec makeLevel00();
LevelSpec makeLevel01();
LevelSpec makeLevel02();
LevelSpec makeLevel03();
LevelSpec makeLevel04();
LevelSpec makeLevel05();
LevelSpec makeLevel06();
LevelSpec makeLevel07();
LevelSpec makeLevel08();
LevelSpec makeLevel10();
LevelSpec makeLevel11();
LevelSpec makeLevel12();
LevelSpec makeLevel13();
LevelSpec makeLevel14();
LevelSpec makeLevel15();
LevelSpec makeLevel16();
LevelSpec makeLevel17();
LevelSpec makeLevel18();
LevelSpec makeLevel20();
LevelSpec makeLevel21();
LevelSpec makeLevel22();
LevelSpec makeLevel23();
LevelSpec makeLevel24();
LevelSpec makeLevel25();
LevelSpec makeLevel26();
LevelSpec makeLevel27();
LevelSpec makeLevel28();
LevelSpec makeLevel30();
LevelSpec makeLevel31();
LevelSpec makeLevel32();
LevelSpec makeLevel33();
LevelSpec makeLevel34();
LevelSpec makeLevel35();
LevelSpec makeLevel36();
LevelSpec makeLevel37();
LevelSpec makeLevel38();
LevelSpec makeLevel40();
LevelSpec makeLevel41();
LevelSpec makeLevel42();
LevelSpec makeLevel43();
LevelSpec makeLevel44();
LevelSpec makeLevel56();
LevelSpec makeLevel57();
LevelSpec makeLevel58();
LevelSpec makeLevel45();
LevelSpec makeLevel46();
LevelSpec makeLevel47();
LevelSpec makeLevel48();
LevelSpec makeLevel50();
LevelSpec makeLevel51();
LevelSpec makeLevel52();
LevelSpec makeLevel53();
LevelSpec makeLevel98();
LevelSpec makeLevel54();
LevelSpec makeLevel60();
LevelSpec makeLevel70();
LevelSpec makeLevel80();
LevelSpec makeLevel90();
LevelSpec makeLevel55();
LevelSpec makeLevelStub(int id);
bool isReservedLevel(int id);
const char* algoDescRu(int algo);
const char* seriesName(int s);
const char* seriesNameRu(int s);
LevelSpec makeLevel(int id);
