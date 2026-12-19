#pragma once
#include <cstdint>
#include <string>

struct LevelSpec {
    int         id = 1;
    std::string name = "Training";
    std::string intro_text;
    std::string intro_art;
    int         loops = 0;
    bool        training = false;
    uint32_t    seed_base = 0xCAFEBABEu;
};

LevelSpec makeLevel01();
LevelSpec makeLevel(int id);
