#include "level.h"
#include <string>

LevelSpec makeLevelStub(int id) {
    static const char* ADJ[] = {
        "Ancient", "Broken", "Cursed", "Frozen", "Burning", "Hidden", "Lost",
        "Silent", "Shattered", "Crimson", "Obsidian", "Crystal", "Haunted",
        "Sacred", "Abyssal", "Astral", "Emerald", "Iron", "Molten", "Spectral",
        "Twilight", "Void", "Wandering", "Eternal", "Forgotten"
    };
    static const char* NOUN[] = {
        "Tomb", "Vault", "Temple", "Station", "Realm", "Nexus", "Core", "Hall",
        "Chamber", "Labyrinth", "Catacomb", "Sanctum", "Spire", "Citadel",
        "Garden", "Library", "Foundry", "Harbor", "Observatory", "Reactor"
    };
    const int n_adj = 25, n_noun = 20;
    const int total = n_adj * n_noun;

    int idx = ((id * 17) + 3) % total;
    if (idx < 0) idx += total;

    auto makeName = [&](int i) {
        int ai = i / n_noun;
        int ni = i % n_noun;
        return std::string(ADJ[ai]) + " " + NOUN[ni];
    };

    std::string name = makeName(idx);
    if (name == "Ancient Tomb" || name == "Cyber Station" || name == "Sector 55") {
        idx = (idx + 1) % total;
        name = makeName(idx);
    }

    LevelSpec s;
    s.id = id;
    s.name = name;
    s.stub = true;
    s.loops = 2;
    s.seed_base = 0xCAFEBABEu;
    return s;
}
