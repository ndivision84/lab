#include "level.h"
#include <string>

bool isReservedLevel(int id) {
    if (id == 77 || id == 78) return true;
    if (id >= 80 && id <= 88) return true;
    if (id >= 90 && id <= 98) return true;
    return false;
}

LevelSpec makeLevelStub(int id) {
    if (id % 10 == 9) {
        LevelSpec s;
        s.id = id;
        s.final = true;
        s.stub = true;
        std::string id_str = std::to_string(id);
        if (id < 10) id_str = "0" + id_str;
        s.name = "Final: Level " + id_str;
        s.loops = 0;
        s.training = false;
        s.seed_base = 0xCAFEBABEu;
        return s;
    }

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

    struct AlgoInfo { const char* name; const char* desc; const char* formula; };
    static const AlgoInfo ALGOS[33] = {
        {"Recursive Backtracking (DFS)", "Depth-first search with a stack; produces a perfect maze (one path).", "E = DFS_tree(V) + R_K"},
        {"Randomized Prim", "Frontier-based expansion; bushy perfect maze with many short dead-ends.", "E = MST(V) by frontier expansion"},
        {"Randomized Kruskal", "Shuffled walls joined by union-find; even, noise-like perfect maze.", "E = MST(V) by union-find on shuffled walls"},
        {"Sidewinder", "Row-by-row horizontal runs with sparse northern doors; layered corridors.", "E = span(V) by row runs + north connections"},
        {"Growing Tree", "Active-set growth with random pick; hybrid tree character.", "E = T(V), T = growing tree (random pick)"},
        {"Aldous-Broder", "Random walk uniform spanning tree; natural organic shape.", "T = UST(V), T = walk(V)"},
        {"Wilson", "Loop-erased random walk; perfectly uniform symmetric tree.", "T = UST(V), T = LERW(V)"},
        {"Braid (dead-end removal)", "DFS tree with every dead-end removed; loops and multiple paths.", "E = T + braid, T = DFS_tree(V), deg(v) >= 2"},
        {"Rooms + Corridors", "Kruskal maze with several open rectangular rooms as landmarks.", "E = Kruskal(V) + rooms(3x3..5x5)"},
        {"Concentric Rings", "Nested rectangular rings with sparse radial doors; move to the center.", "E = rings(V) + radial doors"},
        {"Recursive Subdivision", "Recursively split a rectangle with a wall, one door per wall; fractal.", "E = subdivide(rect) with one door per wall"},
        {"Cellular Automata Caves", "Random grid + CA 4-5 iterations; organic caves with connectivity fix.", "CA rule 4-5, 5 iterations, connectivity fix"},
        {"Eller's algorithm", "Row-by-row union-find; no directional bias.", "E = row-by-row union-find, T = tree(V)"},
        {"Binary Tree", "Each cell opens north or west; diagonal bias.", "E = {(c,r): N or W open}, T = tree(V)"},
        {"Hunt-and-Kill", "Random walk + grid hunt.", "T = DFS_walk(V) + hunt(V)"},
        {"Partial Braid", "DFS tree with 50% dead-end removal.", "E = T + p*braid, T = DFS_tree(V), p = 50%"},
        {"Weighted / Noisy Kruskal", "Kruskal with value-noise edge weights.", "E = MST_w(V), w = value_noise(c,r)"},
        {"Fractal (Sierpinski-style) Subdivision", "Deterministic midpoints, one door per wall.", "E = fractal_subdivide(rect)"},
        {"Spiral (Theta-inspired)", "One winding corridor with random branches.", "E = spiral_path(V) + K branches"},
        {"Weave", "Kruskal tree + crossing cells where turning is forbidden.", "E = T + R_K + weave crossings"},
        {"Voronoi rooms + doors", "Voronoi regions + MST of region doors.", "E = regions(Voronoi) + MST(regions)"},
        {"Vertical Sidewinder", "Sidewinder by columns; vertical corridors with sparse western doors.", "E = span(V) by column runs + west connections"},
        {"Growing Tree (oldest)", "Active-set growth, always pick the oldest cell; BFS-like wave.", "E = T(V), T = growing tree (oldest pick)"},
        {"Growing Tree (mixed)", "Active-set growth with 50/50 oldest/latest pick; hybrid character.", "E = T(V), T = growing tree (mixed pick)"},
        {"Comb", "Parallel horizontal corridors connected by sparse vertical doors.", "E = corridors(V) + K vertical doors"},
    
        {"Circular Theta (spiral doors)", "Concentric rectangular rings with a single rotating door per ring; spiral-like flow.", "E = rings(V) + spiral doors"},
        {"Serpentine (zigzag)", "Long boustrophedon corridors with sparse cross passages.", "E = zigzag(V) + K cross doors"},
        {"Mondrian (Treemap)", "Recursive random (non-midpoint) splits with one door per wall; proportional rectangles.", "E = mondrian_split(rect) with one door per wall"},
        {"Symmetric Mirror", "DFS on left half, mirrored to the right; axis of symmetry at midline.", "E = mirror(DFS_tree(V/2))"},

        {"Multi-start Prim", "Several seed cells grow frontiers simultaneously; islands merge into one spanning tree.", "E = MST(V) by multi-frontier Prim"},
        {"Archipelago / Islands", "Islands (diamond patches) connected by narrow channels; region flood + connectivity fix.", "E = islands(V) + channels + fix"},
        {"Chambered Tree", "Fixed grid of 3x3 chambers connected by L-corridors in a Prim spanning tree.", "E = chambers + Prim(spanning tree)"},
        {"Bridged Braid", "Braid (no dead-ends) with 4-way bridge crossings; turning is forbidden at bridges.", "E = T + braid + bridge crossings"},
};

    static const uint8_t WALLS[33] = {
        TextRenderer::DARK_GRAY, TextRenderer::BRIGHT_CYAN, TextRenderer::DARK_GRAY,
        TextRenderer::BROWN, TextRenderer::BRIGHT_BLUE, TextRenderer::BLUE,
        TextRenderer::LIGHT_GRAY, TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::BROWN, TextRenderer::BRIGHT_CYAN, TextRenderer::BRIGHT_BLUE,
        TextRenderer::BROWN, TextRenderer::BRIGHT_RED, TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::BRIGHT_GREEN, TextRenderer::BRIGHT_MAGENTA, TextRenderer::BLUE,
        TextRenderer::BRIGHT_CYAN, TextRenderer::YELLOW, TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::BRIGHT_BLUE, TextRenderer::DARK_GRAY, TextRenderer::BRIGHT_GREEN,
        TextRenderer::CYAN, TextRenderer::BROWN,
    
        TextRenderer::YELLOW,
        TextRenderer::BRIGHT_GREEN,
        TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::BRIGHT_BLUE,

        TextRenderer::BRIGHT_CYAN,
        TextRenderer::BRIGHT_BLUE,
        TextRenderer::BROWN,
        TextRenderer::BRIGHT_MAGENTA,
};
    static const uint8_t PLAYERS[33] = {
        TextRenderer::BRIGHT_GREEN, TextRenderer::BRIGHT_GREEN, TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::YELLOW, TextRenderer::BRIGHT_GREEN, TextRenderer::BRIGHT_CYAN,
        TextRenderer::YELLOW, TextRenderer::WHITE, TextRenderer::BRIGHT_GREEN,
        TextRenderer::BRIGHT_GREEN, TextRenderer::YELLOW, TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::YELLOW, TextRenderer::WHITE, TextRenderer::BRIGHT_CYAN,
        TextRenderer::BRIGHT_GREEN, TextRenderer::BRIGHT_GREEN, TextRenderer::WHITE,
        TextRenderer::BRIGHT_CYAN, TextRenderer::BRIGHT_GREEN, TextRenderer::YELLOW,
        TextRenderer::BRIGHT_GREEN, TextRenderer::WHITE, TextRenderer::BRIGHT_MAGENTA,
        TextRenderer::BRIGHT_CYAN,
    
        TextRenderer::BRIGHT_CYAN,
        TextRenderer::WHITE,
        TextRenderer::YELLOW,
        TextRenderer::BRIGHT_GREEN,

        TextRenderer::YELLOW,
        TextRenderer::BRIGHT_GREEN,
        TextRenderer::BRIGHT_CYAN,
        TextRenderer::WHITE,
};

    LevelSpec s;
    s.id = id;
    s.name = name;
    s.stub = false;
    s.loops = 0;
    s.seed_base = 0xCAFEBABEu;
    s.algo = id % 33;
    s.algo_name = ALGOS[s.algo].name;
    s.algo_desc = ALGOS[s.algo].desc;
    s.algo_formula = ALGOS[s.algo].formula;
    s.wall_color = WALLS[s.algo];
    s.player_color = PLAYERS[s.algo];
    s.reserved = isReservedLevel(id);
    return s;
}
