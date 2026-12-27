#include "level.h"
#include <string>

bool isReservedLevel(int id) {
    if (id == 77 || id == 78) return true;
    if (id >= 81 && id <= 88) return true;
    if (id >= 91 && id <= 97) return true;
    return false;
}


static const char* ALGOS_RU[33] = {
    "Поиск в глубину со стеком. Создаёт идеальный лабиринт с единственным путём между любыми двумя клетками. K случайных дополнительных стен могут быть удалены после генерации, добавляя петли и короткие пути (K=0 - идеальный лабиринт).",
    "Начните с одной клетки и поддерживайте фронт стен. Многократно выбирайте случайную стену фронта и прорубайте её, если она ведёт в непосещённую клетку; добавляйте стены новой клетки в фронт. Создаёт \"пышный\" идеальный лабиринт с множеством коротких тупиков.",
    "Перемешайте все внутренние стены. Затем соединяйте две клетки, удаляя стену, только если они принадлежат разным множествам union-find. Создаёт шумовой идеальный лабиринт с однородной текстурой и без направленной оси.",
    "Строка за строкой: в каждой строке прорубайте на восток с некоторой вероятностью; иначе закрывайте текущий ряд и прорубайте на север в случайной клетке ряда. Верхняя строка всегда прорубает на восток. Создаёт слоистые горизонтальные коридоры с редкими северными дверями.",
    "Поддерживайте активное множество клеток. Многократно выбирайте случайную активную клетку, прорубайте к случайному непосещённому соседу и добавляйте его в множество; клетки без непосещённых соседей удаляются. Создаёт гибридное дерево между DFS и Prim.",
    "Случайное блуждание по сетке. При первом посещении клетки ребро от предыдущей клетки добавляется в дерево. Создаёт естественное, органичное равномерное остовное дерево без направленной оси.",
    "Для каждой непосещённой клетки выполняется случайное блуждание с удалением петель, пока оно не достигнет растущего дерева. Создаёт абсолютно равномерное, симметричное остовное дерево без направленной оси.",
    "Начните с DFS-дерева и многократно прорубайте одну дополнительную стену в каждом тупике. Удаляет все тупики; каждая клетка теперь имеет степень >= 2. Создаёт петли и несколько путей.",
    "Сгенерируйте лабиринт Крускала, затем вырежьте несколько прямоугольных комнат 3x3 или 5x5 клеток. Комнаты служат естественными ориентирами и создают открытые зоны внутри плотного лабиринта.",
    "Вырежьте клетки в виде вложенных прямоугольных колец. Каждое кольцо соединяется со следующим несколькими случайными радиальными дверями. Создаёт характерную структуру \"движение к центру\".",
    "Рекурсивно разделяйте прямоугольник стеной, оставляя одну дверь на стену. Выбор оси следует по длинной стороне. Создаёт иерархический фрактальный лабиринт.",
    "Случайная начальная сетка стен, затем несколько итераций клеточного автомата (правило 4-5) для выращивания органичных пещер. Связность исправляется после этого через заливку и соединительные проходы.",
    "Построчный лабиринт с union-find. В каждой строке соседние клетки объединяются слева направо случайным образом. Затем каждый класс эквивалентности в строке должен хотя бы раз соединиться вниз. Последняя строка объединяет все оставшиеся классы.",
    "Каждая клетка случайно открывает либо северную, либо западную стену (граничные клетки - принудительно). Создаёт идеальный лабиринт с сильным диагональным смещением - все коридоры стремятся к верхнему левому углу.",
    "Случайное блуждание прорубает коридоры, пока не достигнет тупика. Затем сетка сканируется (сверху слева вниз направо) в поисках непосещённой клетки, соседней с посещённой областью, и блуждание возобновляется оттуда.",
    "DFS-дерево с вероятностной косой: каждый тупик удаляется с вероятностью 50%. Некоторые тупики остаются; петли появляются там, где тупики были прорублены.",
    "Крускал с весами рёбер из гладкого шума значений. Стены в зонах с высоким шумом прорубаются первыми, создавая длинные коридоры там и плотные области в других местах.",
    "Рекурсивное деление с детерминированными серединами и одной дверью на стену. Маленькие области становятся открытыми комнатами. Создаёт фрактальный узор в стиле Серпинского.",
    "Все клетки посещаются в порядке спирали; последовательные клетки вырезаются как один извилистый коридор. Затем открываются случайные ветки между соседними не последовательными клетками.",
    "Дерево Крускала с петлями плюс несколько 4-сторонних перекрёстков, помеченных '+'. На перекрёстке вы должны идти прямо или назад - поворот запрещён. Мосты пересекаются друг над другом.",
    "Грубые клетки назначаются ближайшему случайному семени (манхэттенская диаграмма Вороного). Каждый регион вырезается как открытая комната; комнаты соединяются дверями из MST Крускала по графу смежности регионов.",
    "Та же идея, что Sidewinder, но по столбцам: каждый столбец прорубает на юг случайным образом, закрывая ряды и прорубая на запад. Создаёт вертикальные коридоры с редкими западными дверями.",
    "Growing Tree, который всегда выбирает САМУЮ СТАРУЮ активную клетку (индекс 0). Растёт BFS-подобной волной: ранние ветви длинные и тонкие, затем волна заполняет пространство.",
    "Growing Tree с выбором 50/50 между самой старой (индекс 0) и самой последней активной клеткой. Гибрид между BFS-волной и DFS-нырком - разная глубина ветвей.",
    "Каждая строка вырезается как длинный горизонтальный коридор. Редкие вертикальные двери соединяют соседние строки в случайных столбцах. Похоже на гребень: параллельные коридоры с редкими поперечными проходами.",
    "Концентрические прямоугольные кольца, каждое соединено со следующим ОДНОЙ дверью. Сторона двери вращается (север, восток, юг, запад) по мере движения колец внутрь.",
    "Единый бустрофедон (зигзаг) коридор: строки вырезаются слева направо, затем справа налево, соединяясь на концах. K случайных поперечных дверей добавляют короткие пути.",
    "Рекурсивное деление в стиле картин Мондриана: прямоугольники делятся в СЛУЧАЙНЫХ (не срединных) позициях, всегда по длинной стороне. Одна дверь на стену. Нерегулярная раскладка панелей.",
    "DFS-остовное дерево на ЛЕВОЙ ПОЛОВИНЕ сетки, затем зеркально отражено вправо. Полная лево-правая симметрия относительно центральной оси. Меньше уникальных клеток, но визуально эффектно.",
    "Рандомизированный Prim, но с K семенами вместо одного. Все K фронтов расширяются одновременно и сливаются. Создаёт заметно отличающийся рост от односеменного Prim.",
    "Сетка разбивается на N островов через манхэттенскую диаграмму Вороного; каждый остров вырезается как открытый блоб (манхэттенский радиус <= R). Острова соединены узкими каналами.",
    "Фиксированная сетка камер (по 3x3 клетки, шаг 8). Камеры - открытые области; L-образные коридоры соединяют их в остовное дерево Прима. Большие открытые комнаты и извилистые коридоры.",
    "Braid (удаление тупиков) плюс weave-мосты: некоторые клетки становятся 4-сторонними перекрёстками '+', где нужно идти прямо (нельзя повернуть). Сочетает свободу без тупиков с головоломками мостов."
};

const char* algoDescRu(int algo) {
    if (algo < 0 || algo >= 33) return "";
    return ALGOS_RU[algo];
}

static int stubAlgoForId(int id) {
    if (id >= 61 && id <= 68) {
        static const int m[] = {4, 7, 8, 10, 11, 12, 13, 15};
        return m[id - 61];
    }
    if (id >= 71 && id <= 76) {
        static const int m[] = {16, 17, 18, 21, 22, 23};
        return m[id - 71];
    }
    return id % 33;
}


const char* seriesName(int s) {
    if (s == 1) return "Norse";
    if (s == 2) return "Slavic";
    if (s == 3) return "Egyptian";
    return "";
}

const char* seriesNameRu(int s) {
    if (s == 1) return "Скандинавская";
    if (s == 2) return "Славянская";
    if (s == 3) return "Египетская";
    return "";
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
        {"Recursive Backtracking (DFS)", "Depth-first search with a stack. Produces a perfect maze with a single unique path between any two cells. K random extra walls may be removed afterwards to add loops and shortcuts (K=0 gives a perfect maze).", "E = T + R_K,  T = DFS_tree(V),  |R_K| = K"},
        {"Randomized Prim", "Start from a seed cell and maintain a frontier of walls. Repeatedly pick a random frontier wall and carve it if it leads to an unvisited cell, adding the new cell's walls to the frontier. Produces a bushy perfect maze with many short dead-ends.", "E = MST(V) by frontier expansion"},
        {"Randomized Kruskal", "Shuffle all internal walls. Then join two cells by removing a wall only if they belong to different union-find sets. Produces a noise-like perfect maze with uniform texture and no directional bias.", "E = MST(V) by union-find on shuffled walls"},
        {"Sidewinder", "Row by row: in each row, carve east with some probability; otherwise close the current run and carve north at a random cell of the run. Top row always carves east. Produces layered horizontal corridors with sparse northern doors.", "E = span(V) by row runs + north connections"},
        {"Growing Tree", "Maintain an active set of cells. Repeatedly pick a random active cell, carve to a random unvisited neighbor, add that neighbor to the set; cells with no unvisited neighbors are dropped. Produces a hybrid tree, between DFS (always-pick-latest) and Prim (random pick).", "E = T(V), T = growing tree (random pick)"},
        {"Aldous-Broder", "Random walk over the grid. When a cell is first visited, the edge from the previous cell is added to the tree. Produces a natural, organic uniform spanning tree without directional bias.", "T = UST(V),  T = walk(V)"},
        {"Wilson", "For each unvisited cell, run a loop-erased random walk until it hits the growing tree. Produces a perfectly uniform, symmetric spanning tree with no directional bias.", "T = UST(V),  T = LERW(V)"},
        {"Braid (dead-end removal)", "Start from a DFS spanning tree and repeatedly carve one extra wall at every dead-end. Removes all dead-ends; every cell now has degree >= 2. Produces loops and multiple paths.", "E = T + braid,  T = DFS_tree(V),  deg(v) >= 2"},
        {"Rooms + Corridors", "Generate a Kruskal maze, then carve several rectangular rooms of 3x3 or 5x5 cells into the grid. Rooms serve as natural landmarks and create open areas inside the dense maze.", "E = Kruskal(V) + rooms(3x3..5x5)"},
        {"Concentric Rings", "Carve cells in nested rectangular rings. Each ring is connected to the next by a few random radial doors. Produces a distinctive 'move toward the center' structure.", "E = rings(V) + radial doors"},
        {"Recursive Subdivision", "Recursively split a rectangle with a wall, leaving one door per wall. Choice of axis follows the longer side. Produces a hierarchical fractal-like maze.", "E = subdivide(rect) with one door per wall"},
        {"Cellular Automata Caves", "Random initial grid of walls, then several cellular-automata iterations (4-5 rule) to grow organic caves. Connectivity is fixed afterwards via flood-fill + connecting passages.", "CA rule 4-5, 5 iterations, connectivity fix"},
        {"Eller's algorithm", "Row-by-row union-find maze. In each row, adjacent cells are merged left-to-right at random. Then each equivalence class in the row must connect downward at least once. The last row merges all remaining classes. No directional bias.", "E = row-by-row union-find,  T = tree(V)"},
        {"Binary Tree", "Each cell randomly opens either its north or west wall (boundary cells forced). Produces a perfect maze with a strong diagonal bias - all corridors tend to flow toward the top-left corner.", "E = {(c,r): N or W open},  T = tree(V)"},
        {"Hunt-and-Kill", "Random walk carves corridors until it hits a dead-end. Then the grid is scanned (top-left to bottom-right) for an unvisited cell adjacent to the visited region, and the walk resumes from there.", "T = DFS_walk(V) + hunt(V)"},
        {"Partial Braid", "DFS tree with a probabilistic braid: each dead-end is removed with 50% probability. Some dead-ends remain; loops appear where dead-ends were carved.", "E = T + p*braid,  T = DFS_tree(V),  p = 50%"},
        {"Weighted / Noisy Kruskal", "Kruskal with edge weights from smooth value noise. Walls in high-noise zones are carved first, producing long corridors there and dense areas elsewhere.", "E = MST_w(V),  w = value_noise(c,r)"},
        {"Fractal (Sierpinski-style) Subdivision", "Recursive subdivision with deterministic midpoints and one door per wall. Small regions become open rooms. Produces a fractal, Sierpinski-like pattern.", "E = fractal_subdivide(rect),  one door per wall"},
        {"Spiral (Theta-inspired)", "All cells are visited in spiral order; consecutive cells are carved as a single winding corridor. Random branches are then opened between adjacent non-consecutive cells to add choices.", "E = spiral_path(V) + K branches"},
        {"Weave", "Kruskal tree with loops, plus several 4-way crossing cells marked '+'. At a crossing you must go straight or reverse - turning is forbidden. Bridges cross over each other.", "E = T + R_K + weave crossings,  T = Kruskal(V)"},
        {"Voronoi rooms + doors", "Coarse cells are assigned to the nearest random seed (Manhattan Voronoi). Each region is carved as an open room; rooms are connected by doors from a Kruskal MST on the region adjacency graph.", "E = regions(Voronoi) + MST(regions)"},
        {"Vertical Sidewinder", "Same idea as Sidewinder but column-by-column: each column carves south at random, closing runs and carving west. Produces vertical corridors with sparse western doors.", "E = span(V) by column runs + west connections"},
        {"Growing Tree (oldest)", "Growing Tree that always picks the OLDEST active cell (index 0). Grows a BFS-like wave: early branches are long and thin, then the wave fills in. Symmetric, breadth-first tree.", "E = T(V), T = growing tree (oldest pick)"},
        {"Growing Tree (mixed)", "Growing Tree with 50/50 choice between oldest (index 0) and latest (last) active cell. Hybrid between BFS wave and DFS dive - varied branch depth.", "E = T(V), T = growing tree (mixed pick)"},
        {"Comb", "Every row is carved as a long horizontal corridor. Sparse vertical doors connect adjacent rows at random columns. Looks like a comb: parallel corridors with rare cross-passages.", "E = corridors(V) + K vertical doors"},
        {"Circular Theta (spiral doors)", "Concentric rectangular rings, each connected to the next by a SINGLE door. The door's side rotates (north, east, south, west) as rings go inward. Produces a spiral-like door flow.", "E = rings(V) + spiral doors"},
        {"Serpentine (zigzag)", "A single boustrophedon (zigzag) corridor: rows carved left-to-right, then right-to-left, connected at the ends. K random cross doors add shortcuts.", "E = zigzag(V) + K cross doors"},
        {"Mondrian (Treemap)", "Recursive splitting like Mondrian's paintings: rectangles split at RANDOM (non-midpoint) positions, always splitting the longer dimension. One door per wall. Produces an irregular panel layout.", "E = mondrian_split(rect) with one door per wall"},
        {"Symmetric Mirror", "DFS spanning tree on the LEFT HALF of the grid, then mirrored to the right. Full left-right symmetry around the midline. Fewer unique cells, but visually striking.", "E = mirror(DFS_tree(V/2))"},
        {"Multi-start Prim", "Randomized Prim but with K seed cells instead of one. All K frontiers expand simultaneously and merge. Produces visibly different growth than single-seed Prim.", "E = MST(V) by multi-frontier Prim"},
        {"Archipelago / Islands", "The grid is partitioned into N islands via Manhattan Voronoi; each island is carved as an open blob (Manhattan radius <= R). Islands connected by narrow channels.", "E = islands(V) + channels + fix"},
        {"Chambered Tree", "Fixed grid of chambers (3x3 cells each, spaced by 8). Chambers are open areas; L-shaped corridors connect them in a Prim spanning tree. Big open rooms + winding corridors.", "E = chambers + Prim(spanning tree)"},
        {"Bridged Braid", "Braid (dead-end removal) plus weave bridges: some cells become 4-way '+' crossings where you must go straight (cannot turn). Combines no-dead-ends freedom with bridge puzzles.", "E = T + braid + bridge crossings"}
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
    s.algo = stubAlgoForId(id);
    s.algo_name = ALGOS[s.algo].name;
    s.algo_desc = ALGOS[s.algo].desc;
    s.algo_formula = ALGOS[s.algo].formula;
    s.wall_color = WALLS[s.algo];
    s.player_color = PLAYERS[s.algo];
    s.reserved = isReservedLevel(id);
    return s;
}
