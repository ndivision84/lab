#pragma once
#include "text_renderer.h"
#include "levels/level.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cmath>

class Maze {
public:
    static constexpr int COLS = 79;
    static constexpr int ROWS = 39;
    static constexpr int ARTIFACTS = 5;
    static constexpr int ART_MASK_ALL = (1 << ARTIFACTS) - 1;

    void generate(const LevelSpec& spec);
    void render(TextRenderer& tr) const;
    bool tryMove(int ddx, int ddy);
    void toggleHint();
    void restoreState(int steps, int art_mask, bool has_key, int pc, int pr, bool used_help);

    bool isLevelComplete() const {
        return has_key_ && artifact_mask_ == ART_MASK_ALL &&
               player_col_ == exit_col_ && player_row_ == exit_row_;
    }

    int  level()        const { return level_; }
    int  steps()        const { return steps_; }
    int  optimalSteps() const { return optimal_steps_; }
    bool hasKey()       const { return has_key_; }
    bool isKeyActive()  const { return has_key_ && artifact_mask_ == ART_MASK_ALL; }
    int  artifactMask() const { return artifact_mask_; }
    int  playerCol()    const { return player_col_; }
    int  playerRow()    const { return player_row_; }
    bool usedHelp()     const { return used_help_; }
    int  artifactsCollected() const {
        int c = 0;
        for (int i = 0; i < ARTIFACTS; i++) if (artifact_mask_ & (1 << i)) c++;
        return c;
    }
    int  artifactsTotal() const { return ARTIFACTS; }

    const char* rating() const {
        if (used_help_) return "Bad";
        if (steps_ <= optimal_steps_) return "Super";
        return "Normal";
    }

private:
    bool wall_[ROWS][COLS] = {};
    bool show_path_[ROWS][COLS] = {};
    int  start_col_ = 1, start_row_ = 1;
    int  player_col_ = 1, player_row_ = 1;
    int  key_col_    = 1, key_row_    = 1;
    int  exit_col_   = 1, exit_row_   = 1;
    int  art_col_[ARTIFACTS] = {};
    int  art_row_[ARTIFACTS] = {};
    bool has_key_    = false;
    bool hint_active_ = false;
    bool used_help_  = false;
    int  artifact_mask_ = 0;
    int  steps_      = 0;
    int  optimal_steps_ = 0;
    int  level_      = 1;
    int  loops_      = 0;
    unsigned rng_state_ = 1;
    LevelSpec spec_;
    bool bridge_[ROWS][COLS] = {};
    bool mask_[ROWS][COLS] = {};
    int  last_dx_ = 0, last_dy_ = 0;

    unsigned rng() {
        unsigned x = rng_state_;
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        rng_state_ = x; return x;
    }

    void addLoops(int count);
    void genDFS();
    void genPrim();
    void genKruskal();
    void genSidewinder();
    void genGrowingTree();
    void genAldousBroder();
    void genWilson();
    void genBraid();
    void genRooms();
    void genConcentricRings();
    void genRecursiveSubdivision();
    void subdivide(int c0, int r0, int c1, int r1);
    void genCellularAutomata();
    void genEller();
    void genBinaryTree();
    void genHuntAndKill();
    void genPartialBraid();
    void genWeighted();
    void genFractal();
    void fractalSubdivide(int c0, int r0, int c1, int r1);
    void genSpiral();
    void genWeave();
    void genVoronoi();
    void ensureConnectivity();
    void applyShape(int shape);
    void computeShapeMask(int shape);
    void genMultiStartPrimSeeds(int n, const int* cs, const int* rs);
    void forceCenterBridge();
    void genVerticalSidewinder();
    void genGrowingTreeOldest();
    void genGrowingTreeMixed();
    void genComb();
    void genCircularTheta();
    void genSerpentine();
    void genMondrian();
    void mondrianSplit(int c0, int r0, int c1, int r1);
    void genSymmetricMirror();
    void genMultiStartPrim();
    void genArchipelago();
    void genChamberedTree();
    void genBridgedBraid();
    void placeKeyAndExit();
    void placeArtifacts();
    void computeOptimal();
    void computeHintPath();
    int  findStatePath(int sc, int sr, int start_mask, bool start_key, int start_dir);
    int  bfsMark(int sc, int sr, int tc, int tr);
};

inline void Maze::generate(const LevelSpec& spec) {
    spec_ = spec;
    level_ = spec.id;
    loops_ = spec.loops;
    has_key_ = false;
    hint_active_ = false;
    used_help_ = false;
    artifact_mask_ = 0;
    steps_ = 0;
    optimal_steps_ = 0;

    rng_state_ = spec.seed_base ^ ((unsigned)level_ * 2654435761u);
    if (rng_state_ == 0) rng_state_ = 1;

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) {
            wall_[r][c] = true;
            show_path_[r][c] = false;
            bridge_[r][c] = false;
        }
    last_dx_ = 0;
    last_dy_ = 0;

    int corners[4][2] = {
        {1, 1},
        {COLS - 2, 1},
        {1, ROWS - 2},
        {COLS - 2, ROWS - 2}
    };
    int cidx = (int)(rng() % 4);
    start_col_ = corners[cidx][0];
    start_row_ = corners[cidx][1];
    player_col_ = start_col_;
    player_row_ = start_row_;

    computeShapeMask(spec.shape);
    if (spec.shape != 0 && !mask_[start_row_][start_col_]) {
        int cx = (COLS - 1) / 2;
        int cy = (ROWS - 1) / 2;
        bool found = false;
        if (mask_[cy][cx]) { start_col_ = cx; start_row_ = cy; found = true; }
        for (int r = 1; r < ROWS - 1 && !found; r += 2)
            for (int c = 1; c < COLS - 1 && !found; c += 2)
                if (mask_[r][c]) { start_col_ = c; start_row_ = r; found = true; }
        player_col_ = start_col_;
        player_row_ = start_row_;
    }

    switch (spec.algo) {
        case 1: genPrim(); break;
        case 2: genKruskal(); break;
        case 3: genSidewinder(); break;
        case 4: genGrowingTree(); break;
        case 5: genAldousBroder(); break;
        case 6: genWilson(); break;
        case 7: genBraid(); break;
        case 8: genRooms(); break;
        case 9: genConcentricRings(); break;
        case 10: genRecursiveSubdivision(); break;
        case 11: genCellularAutomata(); break;
        case 12: genEller(); break;
        case 13: genBinaryTree(); break;
        case 14: genHuntAndKill(); break;
        case 15: genPartialBraid(); break;
        case 16: genWeighted(); break;
        case 17: genFractal(); break;
        case 18: genSpiral(); break;
        case 19: genWeave(); break;
        case 20: genVoronoi(); break;
        case 21: genVerticalSidewinder(); break;
        case 22: genGrowingTreeOldest(); break;
        case 23: genGrowingTreeMixed(); break;
        case 24: genComb(); break;
        case 25: genCircularTheta(); break;
        case 26: genSerpentine(); break;
        case 27: genMondrian(); break;
        case 28: genSymmetricMirror(); break;
        case 29:
            if (spec.n_seeds > 0) genMultiStartPrimSeeds(spec.n_seeds, spec.seed_c, spec.seed_r);
            else genMultiStartPrim();
            break;
        case 30: genArchipelago(); break;
        case 31: genChamberedTree(); break;
        case 32: genBridgedBraid(); break;
        default: genDFS(); break;
    }

    for (int c = 0; c < COLS; c++) { wall_[0][c] = true; wall_[ROWS - 1][c] = true; }
    for (int r = 0; r < ROWS; r++) { wall_[r][0] = true; wall_[r][COLS - 1] = true; }

    addLoops(loops_);
    applyShape(spec.shape);
    if (spec.center_bridge) forceCenterBridge();
    placeKeyAndExit();
    placeArtifacts();
    computeOptimal();
}
inline void Maze::genDFS() {
    struct Cell { int c, r; };
    Cell stack[1024];
    int sp = 0;
    stack[sp++] = {start_col_, start_row_};
    wall_[start_row_][start_col_] = false;

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    while (sp > 0) {
        Cell cur = stack[sp - 1];
        int dirs[4] = {0, 1, 2, 3};
        for (int i = 3; i > 0; i--) {
            int j = (int)(rng() % (unsigned)(i + 1));
            int t = dirs[i]; dirs[i] = dirs[j]; dirs[j] = t;
        }
        bool moved = false;
        for (int k = 0; k < 4; k++) {
            int d = dirs[k];
            int nc = cur.c + dc[d];
            int nr = cur.r + dr[d];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && wall_[nr][nc]) {
                wall_[cur.r + dr[d] / 2][cur.c + dc[d] / 2] = false;
                wall_[nr][nc] = false;
                stack[sp++] = {nc, nr};
                moved = true;
                break;
            }
        }
        if (!moved) sp--;
    }
}

inline void Maze::genPrim() {
    bool in_maze[ROWS][COLS] = {};
    struct Edge { int c1, r1, c2, r2; };
    Edge frontier[ROWS * COLS];
    int fn = 0;

    in_maze[start_row_][start_col_] = true;
    wall_[start_row_][start_col_] = false;

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    auto addFrontier = [&](int c, int r) {
        for (int k = 0; k < 4; k++) {
            int nc = c + dc[k], nr = r + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc]) {
                frontier[fn++] = {c, r, nc, nr};
            }
        }
    };
    addFrontier(start_col_, start_row_);

    while (fn > 0) {
        int idx = (int)(rng() % (unsigned)fn);
        Edge e = frontier[idx];
        frontier[idx] = frontier[--fn];
        if (in_maze[e.r2][e.c2]) continue;
        in_maze[e.r2][e.c2] = true;
        wall_[e.r2][e.c2] = false;
        wall_[(e.r1 + e.r2) / 2][(e.c1 + e.c2) / 2] = false;
        addFrontier(e.c2, e.r2);
    }
}

inline void Maze::genKruskal() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    struct Wall { int c, r; };
    Wall walls[ROWS * COLS];
    int wn = 0;
    for (int r = 1; r < ROWS - 1; r++) {
        for (int c = 1; c < COLS - 1; c++) {
            if (!wall_[r][c]) continue;
            bool horiz = (r % 2 == 0 && c % 2 == 1);
            bool vert  = (r % 2 == 1 && c % 2 == 0);
            if (horiz || vert) walls[wn++] = {c, r};
        }
    }
    for (int i = wn - 1; i > 0; i--) {
        int j = (int)(rng() % (unsigned)(i + 1));
        Wall t = walls[i]; walls[i] = walls[j]; walls[j] = t;
    }

    int W = COLS / 2, H = ROWS / 2;
    int parent[W * H];
    for (int i = 0; i < W * H; i++) parent[i] = i;
    auto find = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };
    for (int i = 0; i < wn; i++) {
        int c = walls[i].c, r = walls[i].r;
        int c1, r1, c2, r2;
        if (r % 2 == 0) { c1 = c; r1 = r - 1; c2 = c; r2 = r + 1; }
        else            { c1 = c - 1; r1 = r; c2 = c + 1; r2 = r; }
        int a = (r1 / 2) * W + (c1 / 2);
        int b = (r2 / 2) * W + (c2 / 2);
        int ra = find(a), rb = find(b);
        if (ra != rb) { parent[ra] = rb; wall_[r][c] = false; }
    }
}

inline void Maze::genSidewinder() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    for (int r = 1; r < ROWS - 1; r += 2) {
        int run_start = 1;
        bool at_north = (r == 1);
        for (int c = 1; c < COLS - 1; c += 2) {
            bool at_east = (c + 2 >= COLS - 1);
            bool carve_east = false;
            if (!at_east) {
                carve_east = at_north ? true : ((rng() & 1u) == 0);
            }
            if (carve_east) {
                wall_[r][c + 1] = false;
            } else {
                int run_len = (c - run_start) / 2 + 1;
                int pick = run_start + 2 * (int)(rng() % (unsigned)run_len);
                if (!at_north) wall_[r - 1][pick] = false;
                run_start = c + 2;
            }
        }
    }
}

inline void Maze::genGrowingTree() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    struct Cell { int c, r; };
    Cell active[COLS * ROWS];
    int an = 0;
    bool in_maze[ROWS][COLS] = {};

    in_maze[start_row_][start_col_] = true;
    active[an++] = {start_col_, start_row_};

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    while (an > 0) {
        int idx = (int)(rng() % (unsigned)an);
        Cell cur = active[idx];
        int nbrs[4]; int nn = 0;
        for (int k = 0; k < 4; k++) {
            int nc = cur.c + dc[k], nr = cur.r + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc])
                nbrs[nn++] = k;
        }
        if (nn == 0) { active[idx] = active[--an]; continue; }
        int k = nbrs[(int)(rng() % (unsigned)nn)];
        int nc = cur.c + dc[k], nr = cur.r + dr[k];
        in_maze[nr][nc] = true;
        wall_[(cur.r + nr) / 2][(cur.c + nc) / 2] = false;
        active[an++] = {nc, nr};
    }
}

inline void Maze::genAldousBroder() {
    bool visited[ROWS][COLS] = {};
    int c = start_col_, r = start_row_;
    visited[r][c] = true;
    wall_[r][c] = false;

    int total = ((COLS - 1) / 2) * ((ROWS - 1) / 2);
    int count = 1;

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    while (count < total) {
        int k = (int)(rng() % 4);
        int nc = c + dc[k], nr = r + dr[k];
        if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
        if (!visited[nr][nc]) {
            visited[nr][nc] = true;
            wall_[(r + nr) / 2][(c + nc) / 2] = false;
            wall_[nr][nc] = false;
            count++;
        }
        c = nc; r = nr;
    }
}

inline void Maze::genWilson() {
    bool in_tree[ROWS][COLS] = {};
    in_tree[start_row_][start_col_] = true;
    wall_[start_row_][start_col_] = false;

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    int total = ((COLS - 1) / 2) * ((ROWS - 1) / 2);
    int placed = 1;

    for (int sr = 1; sr < ROWS - 1 && placed < total; sr += 2) {
        for (int sc = 1; sc < COLS - 1 && placed < total; sc += 2) {
            if (in_tree[sr][sc]) continue;

            int pc[COLS * ROWS], pr[COLS * ROWS];
            int pn = 0;
            int c = sc, r = sr;

            while (!in_tree[r][c]) {
                int found = -1;
                for (int i = 0; i < pn; i++) {
                    if (pc[i] == c && pr[i] == r) { found = i; break; }
                }
                if (found >= 0) {
                    pn = found + 1;
                } else {
                    pc[pn] = c; pr[pn] = r; pn++;
                }
                int k = (int)(rng() % 4);
                int nc = c + dc[k], nr = r + dr[k];
                if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
                c = nc; r = nr;
            }

            wall_[(r + pr[pn - 1]) / 2][(c + pc[pn - 1]) / 2] = false;
            for (int i = pn - 1; i >= 0; i--) {
                if (!in_tree[pr[i]][pc[i]]) {
                    in_tree[pr[i]][pc[i]] = true;
                    wall_[pr[i]][pc[i]] = false;
                    placed++;
                }
                if (i > 0) {
                    wall_[(pr[i - 1] + pr[i]) / 2][(pc[i - 1] + pc[i]) / 2] = false;
                }
            }
        }
    }
}

inline void Maze::genBraid() {
    genDFS();

    for (int iter = 0; iter < 12; iter++) {
        int dead_c[COLS * ROWS / 4], dead_r[COLS * ROWS / 4], dn = 0;
        for (int r = 1; r < ROWS - 1; r += 2) {
            for (int c = 1; c < COLS - 1; c += 2) {
                if (wall_[r][c]) continue;
                int deg = 0;
                if (r - 2 >= 1 && !wall_[r - 2][c]) deg++;
                if (r + 2 <= ROWS - 2 && !wall_[r + 2][c]) deg++;
                if (c - 2 >= 1 && !wall_[r][c - 2]) deg++;
                if (c + 2 <= COLS - 2 && !wall_[r][c + 2]) deg++;
                if (deg == 1) { dead_c[dn] = c; dead_r[dn] = r; dn++; }
            }
        }
        if (dn == 0) break;

        for (int i = 0; i < dn; i++) {
            int c = dead_c[i], r = dead_r[i];
            int cand[4], cn = 0;
            if (r - 2 >= 1 && wall_[r - 2][c] && wall_[r - 1][c]) cand[cn++] = 0;
            if (r + 2 <= ROWS - 2 && wall_[r + 2][c] && wall_[r + 1][c]) cand[cn++] = 1;
            if (c - 2 >= 1 && wall_[r][c - 2] && wall_[r][c - 1]) cand[cn++] = 2;
            if (c + 2 <= COLS - 2 && wall_[r][c + 2] && wall_[r][c + 1]) cand[cn++] = 3;
            if (cn == 0) continue;
            int k = cand[(int)(rng() % (unsigned)cn)];
            if (k == 0) { wall_[r - 1][c] = false; wall_[r - 2][c] = false; }
            else if (k == 1) { wall_[r + 1][c] = false; wall_[r + 2][c] = false; }
            else if (k == 2) { wall_[r][c - 1] = false; wall_[r][c - 2] = false; }
            else if (k == 3) { wall_[r][c + 1] = false; wall_[r][c + 2] = false; }
        }
    }
}

inline void Maze::genRooms() {
    genKruskal();

    const int N_ROOMS = 5;
    int room_c[8], room_r[8], room_w[8], room_h[8];
    int placed = 0;

    for (int attempt = 0; attempt < 300 && placed < N_ROOMS; attempt++) {
        int w = 3 + 2 * (int)(rng() % 2);
        int h = 3 + 2 * (int)(rng() % 2);
        int cx_max = (COLS - 2 - w) / 2;
        int cy_max = (ROWS - 2 - h) / 2;
        if (cx_max <= 0 || cy_max <= 0) continue;
        int cx = 1 + 2 * (int)(rng() % (unsigned)cx_max);
        int cy = 1 + 2 * (int)(rng() % (unsigned)cy_max);

        bool overlap = false;
        for (int i = 0; i < placed; i++) {
            if (cx < room_c[i] + room_w[i] + 2 && cx + w + 2 > room_c[i] &&
                cy < room_r[i] + room_h[i] + 2 && cy + h + 2 > room_r[i]) {
                overlap = true; break;
            }
        }
        if (overlap) continue;
        room_c[placed] = cx; room_r[placed] = cy;
        room_w[placed] = w; room_h[placed] = h;
        placed++;
    }

    for (int i = 0; i < placed; i++) {
        for (int r = room_r[i]; r < room_r[i] + room_h[i]; r++) {
            for (int c = room_c[i]; c < room_c[i] + room_w[i]; c++) {
                wall_[r][c] = false;
            }
        }
    }
}

inline void Maze::genConcentricRings() {
    for (int k = 0; ; k++) {
        int c0 = 1 + 2 * k, r0 = 1 + 2 * k;
        int c1 = COLS - 2 - 2 * k, r1 = ROWS - 2 - 2 * k;
        if (c0 > c1 || r0 > r1) break;

        for (int c = c0; c <= c1; c += 2) { wall_[r0][c] = false; wall_[r1][c] = false; }
        for (int c = c0; c < c1; c += 2) { wall_[r0][c + 1] = false; wall_[r1][c + 1] = false; }
        for (int r = r0; r <= r1; r += 2) { wall_[r][c0] = false; wall_[r][c1] = false; }
        for (int r = r0; r < r1; r += 2) { wall_[r + 1][c0] = false; wall_[r + 1][c1] = false; }

        int nc0 = c0 + 2, nr0 = r0 + 2, nc1 = c1 - 2, nr1 = r1 - 2;
        if (nc0 <= nc1 && nr0 <= nr1) {
            int doors = 2 + (int)(rng() % 3);
            for (int d = 0; d < doors; d++) {
                int side = (int)(rng() % 4);
                if (side == 0) {
                    int steps = (nc1 - nc0) / 2 + 1;
                    int c = nc0 + 2 * (int)(rng() % (unsigned)steps);
                    wall_[r0 + 1][c] = false;
                } else if (side == 1) {
                    int steps = (nc1 - nc0) / 2 + 1;
                    int c = nc0 + 2 * (int)(rng() % (unsigned)steps);
                    wall_[r1 - 1][c] = false;
                } else if (side == 2) {
                    int steps = (nr1 - nr0) / 2 + 1;
                    int r = nr0 + 2 * (int)(rng() % (unsigned)steps);
                    wall_[r][c0 + 1] = false;
                } else {
                    int steps = (nr1 - nr0) / 2 + 1;
                    int r = nr0 + 2 * (int)(rng() % (unsigned)steps);
                    wall_[r][c1 - 1] = false;
                }
            }
        }
    }
}

inline void Maze::subdivide(int c0, int r0, int c1, int r1) {
    if (c1 - c0 < 2 || r1 - r0 < 2) return;
    int w = (c1 - c0) / 2 + 1;
    int h = (r1 - r0) / 2 + 1;
    bool horizontal;
    if (w > h) horizontal = false;
    else if (h > w) horizontal = true;
    else horizontal = (rng() & 1u) != 0;

    if (!horizontal) {
        int cols = (c1 - c0) / 2;
        int idx = (int)(rng() % (unsigned)cols);
        int cw = c0 + 1 + 2 * idx;
        for (int r = r0; r <= r1; r++) wall_[r][cw] = true;
        int rows = (r1 - r0) / 2 + 1;
        int rd = r0 + 2 * (int)(rng() % (unsigned)rows);
        wall_[rd][cw] = false;
        subdivide(c0, r0, cw - 1, r1);
        subdivide(cw + 1, r0, c1, r1);
    } else {
        int rows = (r1 - r0) / 2;
        int idx = (int)(rng() % (unsigned)rows);
        int rw = r0 + 1 + 2 * idx;
        for (int c = c0; c <= c1; c++) wall_[rw][c] = true;
        int cols = (c1 - c0) / 2 + 1;
        int cd = c0 + 2 * (int)(rng() % (unsigned)cols);
        wall_[rw][cd] = false;
        subdivide(c0, r0, c1, rw - 1);
        subdivide(c0, rw + 1, c1, r1);
    }
}

inline void Maze::genRecursiveSubdivision() {
    for (int r = 1; r < ROWS - 1; r++)
        for (int c = 1; c < COLS - 1; c++)
            wall_[r][c] = false;
    subdivide(1, 1, COLS - 2, ROWS - 2);
}

inline void Maze::genCellularAutomata() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = (rng() % 100) < 45;

    wall_[start_row_][start_col_] = false;

    for (int iter = 0; iter < 5; iter++) {
        bool next[ROWS][COLS] = {};
        for (int r = 1; r < ROWS - 1; r += 2) {
            for (int c = 1; c < COLS - 1; c += 2) {
                int walls = 0;
                for (int dr = -2; dr <= 2; dr += 2) {
                    for (int dc = -2; dc <= 2; dc += 2) {
                        if (dr == 0 && dc == 0) continue;
                        int nr = r + dr, nc = c + dc;
                        if (nr <= 0 || nr >= ROWS - 1 || nc <= 0 || nc >= COLS - 1) walls++;
                        else if (wall_[nr][nc]) walls++;
                    }
                }
                next[r][c] = (walls >= 5);
            }
        }
        for (int r = 1; r < ROWS - 1; r += 2)
            for (int c = 1; c < COLS - 1; c += 2)
                wall_[r][c] = next[r][c];
    }
    wall_[start_row_][start_col_] = false;

    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            if (c + 2 < COLS - 1) wall_[r][c + 1] = wall_[r][c] || wall_[r][c + 2];
            if (r + 2 < ROWS - 1) wall_[r + 1][c] = wall_[r][c] || wall_[r + 2][c];
        }
    }
    for (int r = 0; r < ROWS; r += 2)
        for (int c = 0; c < COLS; c += 2)
            wall_[r][c] = true;

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    int comp[ROWS][COLS];
    memset(comp, -1, sizeof(comp));
    int cid = 0;
    int qc[ROWS * COLS], qr[ROWS * COLS];

    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            if (wall_[r][c] || comp[r][c] != -1) continue;
            int head = 0, tail = 0;
            qc[tail] = c; qr[tail] = r; tail++;
            comp[r][c] = cid;
            while (head < tail) {
                int cc = qc[head], rr = qr[head]; head++;
                for (int k = 0; k < 4; k++) {
                    int nc = cc + dc[k], nr = rr + dr[k];
                    if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
                    if (wall_[nr][nc]) continue;
                    if (wall_[(rr + nr) / 2][(cc + nc) / 2]) continue;
                    if (comp[nr][nc] != -1) continue;
                    comp[nr][nc] = cid;
                    qc[tail] = nc; qr[tail] = nr; tail++;
                }
            }
            cid++;
        }
    }

    int start_cid = comp[start_row_][start_col_];
    for (int id = 0; id < cid; id++) {
        if (id == start_cid) continue;
        int c1 = -1, r1 = -1, c2 = -1, r2 = -1;
        for (int r = 1; r < ROWS - 1 && c1 < 0; r += 2)
            for (int c = 1; c < COLS - 1; c += 2)
                if (comp[r][c] == id) { c1 = c; r1 = r; break; }
        for (int r = 1; r < ROWS - 1 && c2 < 0; r += 2)
            for (int c = 1; c < COLS - 1; c += 2)
                if (comp[r][c] == start_cid) { c2 = c; r2 = r; break; }
        if (c1 < 0 || c2 < 0) continue;

        int cc = c1, rr = r1;
        while (cc != c2) {
            int step = (c2 > cc) ? 2 : -2;
            int nc = cc + step;
            if (nc <= 0 || nc >= COLS - 1) break;
            wall_[rr][cc + step / 2] = false;
            wall_[rr][nc] = false;
            cc = nc;
        }
        while (rr != r2) {
            int step = (r2 > rr) ? 2 : -2;
            int nr = rr + step;
            if (nr <= 0 || nr >= ROWS - 1) break;
            wall_[rr + step / 2][cc] = false;
            wall_[nr][cc] = false;
            rr = nr;
        }
    }
}

inline void Maze::genEller() {
    const int W = (COLS - 1) / 2;
    const int H = (ROWS - 1) / 2;

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if ((r & 1) && (c & 1)) wall_[r][c] = false;

    int parent[W * H];
    for (int i = 0; i < W * H; i++) parent[i] = i;
    auto find = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };
    auto unite = [&](int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra != rb) parent[ra] = rb;
    };

    for (int r = 0; r < H; r++) {
        int sy = 2 * r + 1;
        if (r < H - 1) {
            for (int c = 0; c < W - 1; c++) {
                int a = r * W + c;
                int b = r * W + c + 1;
                if (find(a) != find(b) && (rng() % 100) < 50) {
                    unite(a, b);
                    wall_[sy][2 * c + 2] = false;
                }
            }
            bool connected_down[64];
            for (int c = 0; c < W; c++) connected_down[c] = false;

            for (int c = 0; c < W; c++) {
                if ((rng() % 100) < 30) {
                    wall_[sy + 1][2 * c + 1] = false;
                    connected_down[c] = true;
                    unite(r * W + c, (r + 1) * W + c);
                }
            }
            for (int c = 0; c < W; c++) {
                int g = find(r * W + c);
                bool has_down = false;
                for (int cc = 0; cc < W; cc++) {
                    if (find(r * W + cc) == g && connected_down[cc]) {
                        has_down = true;
                        break;
                    }
                }
                if (!has_down) {
                    int candidates[64], cn = 0;
                    for (int cc = 0; cc < W; cc++)
                        if (find(r * W + cc) == g) candidates[cn++] = cc;
                    int pick = candidates[(int)(rng() % (unsigned)cn)];
                    wall_[sy + 1][2 * pick + 1] = false;
                    connected_down[pick] = true;
                    unite(r * W + pick, (r + 1) * W + pick);
                }
            }
        } else {
            for (int c = 0; c < W - 1; c++) {
                int a = r * W + c;
                int b = r * W + c + 1;
                if (find(a) != find(b)) {
                    unite(a, b);
                    wall_[sy][2 * c + 2] = false;
                }
            }
        }
    }
}

inline void Maze::genBinaryTree() {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if ((r & 1) && (c & 1)) wall_[r][c] = false;

    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            bool can_north = (r > 1);
            bool can_west  = (c > 1);
            if (!can_north && !can_west) continue;

            bool pick_north;
            if (!can_north) pick_north = false;
            else if (!can_west) pick_north = true;
            else pick_north = (rng() & 1u) != 0;

            if (pick_north) wall_[r - 1][c] = false;
            else            wall_[r][c - 1] = false;
        }
    }
}

inline void Maze::genHuntAndKill() {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if ((r & 1) && (c & 1)) wall_[r][c] = false;

    const int W = (COLS - 1) / 2;
    const int H = (ROWS - 1) / 2;
    bool visited[64][64] = {};

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    int cur_c = 2 * (int)(rng() % (unsigned)W) + 1;
    int cur_r = 2 * (int)(rng() % (unsigned)H) + 1;
    visited[cur_r / 2][cur_c / 2] = true;

    int total = W * H;
    int count = 1;

    while (count < total) {
        bool moved = false;
        int dirs[4] = {0, 1, 2, 3};
        for (int i = 3; i > 0; i--) {
            int j = (int)(rng() % (unsigned)(i + 1));
            int t = dirs[i]; dirs[i] = dirs[j]; dirs[j] = t;
        }
        for (int k = 0; k < 4; k++) {
            int d = dirs[k];
            int nc = cur_c + dc[d], nr = cur_r + dr[d];
            if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
            if (visited[nr / 2][nc / 2]) continue;
            wall_[(cur_r + nr) / 2][(cur_c + nc) / 2] = false;
            visited[nr / 2][nc / 2] = true;
            count++;
            cur_c = nc; cur_r = nr;
            moved = true;
            break;
        }
        if (moved) continue;

        bool found = false;
        for (int r = 0; r < H && !found; r++) {
            for (int c = 0; c < W && !found; c++) {
                if (visited[r][c]) continue;
                int sc = 2 * c + 1, sr = 2 * r + 1;
                int nn[4], nnc = 0;
                for (int k = 0; k < 4; k++) {
                    int nc = sc + dc[k], nr = sr + dr[k];
                    if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
                    if (visited[nr / 2][nc / 2]) nn[nnc++] = k;
                }
                if (nnc == 0) continue;
                int k = nn[(int)(rng() % (unsigned)nnc)];
                int nc = sc + dc[k], nr = sr + dr[k];
                wall_[(sr + nr) / 2][(sc + nc) / 2] = false;
                visited[r][c] = true;
                count++;
                cur_c = sc; cur_r = sr;
                found = true;
            }
        }
        if (!found) break;
    }
}

inline void Maze::genPartialBraid() {
    genDFS();
    for (int iter = 0; iter < 3; iter++) {
        for (int r = 1; r < ROWS - 1; r += 2) {
            for (int c = 1; c < COLS - 1; c += 2) {
                if (wall_[r][c]) continue;
                int deg = 0;
                if (r - 2 >= 1 && !wall_[r - 2][c]) deg++;
                if (r + 2 <= ROWS - 2 && !wall_[r + 2][c]) deg++;
                if (c - 2 >= 1 && !wall_[r][c - 2]) deg++;
                if (c + 2 <= COLS - 2 && !wall_[r][c + 2]) deg++;
                if (deg == 1 && (rng() % 100) < 50) {
                    int cand[4], cn = 0;
                    if (r - 2 >= 1 && wall_[r - 2][c] && wall_[r - 1][c]) cand[cn++] = 0;
                    if (r + 2 <= ROWS - 2 && wall_[r + 2][c] && wall_[r + 1][c]) cand[cn++] = 1;
                    if (c - 2 >= 1 && wall_[r][c - 2] && wall_[r][c - 1]) cand[cn++] = 2;
                    if (c + 2 <= COLS - 2 && wall_[r][c + 2] && wall_[r][c + 1]) cand[cn++] = 3;
                    if (cn == 0) continue;
                    int k = cand[rng() % cn];
                    if (k == 0) { wall_[r - 1][c] = false; wall_[r - 2][c] = false; }
                    else if (k == 1) { wall_[r + 1][c] = false; wall_[r + 2][c] = false; }
                    else if (k == 2) { wall_[r][c - 1] = false; wall_[r][c - 2] = false; }
                    else if (k == 3) { wall_[r][c + 1] = false; wall_[r][c + 2] = false; }
                }
            }
        }
    }
}

inline void Maze::genWeighted() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    struct WEdge { int c, r; float w; };
    WEdge edges[ROWS * COLS];
    int en = 0;
    auto noise = [](int c, int r) -> float {
        unsigned h = (unsigned)(c * 374761393 + r * 668265263);
        h = (h ^ (h >> 13)) * 1274126177u;
        h = h ^ (h >> 16);
        return (float)(h & 0xFFFF) / 65535.0f;
    };
    auto smoothNoise = [&](int c, int r) -> float {
        int gc = c / 4, gr = r / 4;
        float fx = (float)(c % 4) / 4.0f;
        float fy = (float)(r % 4) / 4.0f;
        float n00 = noise(gc, gr);
        float n10 = noise(gc + 1, gr);
        float n01 = noise(gc, gr + 1);
        float n11 = noise(gc + 1, gr + 1);
        float nx0 = n00 * (1 - fx) + n10 * fx;
        float nx1 = n01 * (1 - fx) + n11 * fx;
        return nx0 * (1 - fy) + nx1 * fy;
    };

    for (int r = 1; r < ROWS - 1; r++) {
        for (int c = 1; c < COLS - 1; c++) {
            if (!wall_[r][c]) continue;
            bool horiz = (r % 2 == 0 && c % 2 == 1);
            bool vert  = (r % 2 == 1 && c % 2 == 0);
            if (!horiz && !vert) continue;
            float w = smoothNoise(c, r) + 0.2f * noise(c, r);
            edges[en++] = {c, r, w};
        }
    }

    std::sort(edges, edges + en, [](const WEdge& a, const WEdge& b) {
        return a.w > b.w;
    });

    int W = COLS / 2, H = ROWS / 2;
    int parent[W * H];
    for (int i = 0; i < W * H; i++) parent[i] = i;
    auto find = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };

    for (int i = 0; i < en; i++) {
        int c = edges[i].c, r = edges[i].r;
        int c1, r1, c2, r2;
        if (r % 2 == 0) { c1 = c; r1 = r - 1; c2 = c; r2 = r + 1; }
        else            { c1 = c - 1; r1 = r; c2 = c + 1; r2 = r; }
        int a = (r1 / 2) * W + (c1 / 2);
        int b = (r2 / 2) * W + (c2 / 2);
        int ra = find(a), rb = find(b);
        if (ra != rb) { parent[ra] = rb; wall_[r][c] = false; }
    }
}

inline void Maze::fractalSubdivide(int c0, int r0, int c1, int r1) {
    int w = c1 - c0 + 1;
    int h = r1 - r0 + 1;
    if (w < 4 && h < 4) {
        for (int r = r0; r <= r1; r++)
            for (int c = c0; c <= c1; c++)
                if (r % 2 == 0 || c % 2 == 0) wall_[r][c] = false;
        return;
    }
    if (w >= h) {
        int mid = (c0 + c1) / 2;
        if (mid % 2 != 0) mid++;
        if (mid <= c0 || mid >= c1) {
            for (int r = r0; r <= r1; r++)
                for (int c = c0; c <= c1; c++)
                    if (r % 2 == 0 || c % 2 == 0) wall_[r][c] = false;
            return;
        }
        for (int r = r0; r <= r1; r++) wall_[r][mid] = true;
        int door_r = (r0 + r1) / 2;
        if (door_r % 2 == 0) door_r++;
        if (door_r < r0 || door_r > r1) door_r = r0;
        wall_[door_r][mid] = false;
        fractalSubdivide(c0, r0, mid - 1, r1);
        fractalSubdivide(mid + 1, r0, c1, r1);
    } else {
        int mid = (r0 + r1) / 2;
        if (mid % 2 != 0) mid++;
        if (mid <= r0 || mid >= r1) {
            for (int r = r0; r <= r1; r++)
                for (int c = c0; c <= c1; c++)
                    if (r % 2 == 0 || c % 2 == 0) wall_[r][c] = false;
            return;
        }
        for (int c = c0; c <= c1; c++) wall_[mid][c] = true;
        int door_c = (c0 + c1) / 2;
        if (door_c % 2 == 0) door_c++;
        if (door_c < c0 || door_c > c1) door_c = c0;
        wall_[mid][door_c] = false;
        fractalSubdivide(c0, r0, c1, mid - 1);
        fractalSubdivide(c0, mid + 1, c1, r1);
    }
}

inline void Maze::genFractal() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    fractalSubdivide(1, 1, COLS - 2, ROWS - 2);
}

inline void Maze::genSpiral() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    const int W = (COLS - 1) / 2;
    const int H = (ROWS - 1) / 2;
    static int oc[COLS * ROWS], orr[COLS * ROWS];
    int on = 0;
    int top = 0, bot = H - 1, left = 0, right = W - 1;
    while (top <= bot && left <= right) {
        for (int c = left; c <= right; c++) { oc[on] = c; orr[on] = top; on++; }
        top++;
        for (int r = top; r <= bot; r++) { oc[on] = right; orr[on] = r; on++; }
        right--;
        if (top <= bot) {
            for (int c = right; c >= left; c--) { oc[on] = c; orr[on] = bot; on++; }
            bot--;
        }
        if (left <= right) {
            for (int r = bot; r >= top; r--) { oc[on] = left; orr[on] = r; on++; }
            left++;
        }
    }

    for (int i = 0; i + 1 < on; i++) {
        int gx1 = 2 * oc[i] + 1, gy1 = 2 * orr[i] + 1;
        int gx2 = 2 * oc[i + 1] + 1, gy2 = 2 * orr[i + 1] + 1;
        wall_[(gy1 + gy2) / 2][(gx1 + gx2) / 2] = false;
    }

    int branches = 40;
    for (int b = 0; b < branches; b++) {
        int c = (int)(rng() % (unsigned)W);
        int r = (int)(rng() % (unsigned)H);
        int dir = (int)(rng() % 2);
        int nc = c, nr = r;
        if (dir == 0) { if (c + 1 < W) nc = c + 1; else continue; }
        else          { if (r + 1 < H) nr = r + 1; else continue; }
        int gx1 = 2 * c + 1, gy1 = 2 * r + 1;
        int gx2 = 2 * nc + 1, gy2 = 2 * nr + 1;
        wall_[(gy1 + gy2) / 2][(gx1 + gx2) / 2] = false;
    }
}

inline void Maze::genWeave() {
    genKruskal();

    int cand_c[COLS * ROWS / 4], cand_r[COLS * ROWS / 4], cn = 0;
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2) {
            if (wall_[r][c]) continue;
            if (c == start_col_ && r == start_row_) continue;
            cand_c[cn] = c; cand_r[cn] = r; cn++;
        }

    for (int i = cn - 1; i > 0; i--) {
        int j = (int)(rng() % (unsigned)(i + 1));
        int tc = cand_c[i]; cand_c[i] = cand_c[j]; cand_c[j] = tc;
        int tr = cand_r[i]; cand_r[i] = cand_r[j]; cand_r[j] = tr;
    }

    int bridges = 12;
    int placed = 0;
    for (int i = 0; i < cn && placed < bridges; i++) {
        int c = cand_c[i], r = cand_r[i];
        if (bridge_[r][c]) continue;
        bool hasV = (r - 1 >= 1 && !wall_[r - 1][c]) || (r + 1 <= ROWS - 2 && !wall_[r + 1][c]);
        if (hasV) {
            if (c - 1 >= 1) wall_[r][c - 1] = false;
            if (c + 1 <= COLS - 2) wall_[r][c + 1] = false;
        } else {
            if (r - 1 >= 1) wall_[r - 1][c] = false;
            if (r + 1 <= ROWS - 2) wall_[r + 1][c] = false;
        }
        bridge_[r][c] = true;
        placed++;
    }
}

inline void Maze::genVoronoi() {
    const int W = (COLS - 1) / 2;
    const int H = (ROWS - 1) / 2;
    const int K = 9;
    int seedc[16], seedr[16];
    for (int i = 0; i < K; i++) {
        seedc[i] = (int)(rng() % (unsigned)W);
        seedr[i] = (int)(rng() % (unsigned)H);
    }

    static int reg[ROWS][COLS];
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            int best = 0, bd = 1000000;
            for (int i = 0; i < K; i++) {
                int d = abs(c - seedc[i]) + abs(r - seedr[i]);
                if (d < bd) { bd = d; best = i; }
            }
            reg[2 * r + 1][2 * c + 1] = best;
        }
    }

    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            int g = reg[r][c];
            if (c + 2 < COLS - 1 && reg[r][c + 2] == g) wall_[r][c + 1] = false;
            if (r + 2 < ROWS - 1 && reg[r + 2][c] == g) wall_[r + 1][c] = false;
        }
    }

    struct Edge { int rA, rB, wc, wr; };
    static Edge edges[ROWS * COLS];
    int en = 0;
    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            int g = reg[r][c];
            if (c + 2 < COLS - 1 && reg[r][c + 2] != g) {
                edges[en++] = {g, reg[r][c + 2], c + 1, r};
            }
            if (r + 2 < ROWS - 1 && reg[r + 2][c] != g) {
                edges[en++] = {g, reg[r + 2][c], c, r + 1};
            }
        }
    }
    for (int i = en - 1; i > 0; i--) {
        int j = (int)(rng() % (unsigned)(i + 1));
        Edge t = edges[i]; edges[i] = edges[j]; edges[j] = t;
    }

    int parent[16];
    for (int i = 0; i < K; i++) parent[i] = i;
    auto find = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };
    int doors = 0;
    for (int i = 0; i < en && doors < K - 1; i++) {
        int ra = find(edges[i].rA), rb = find(edges[i].rB);
        if (ra != rb) {
            parent[ra] = rb;
            wall_[edges[i].wr][edges[i].wc] = false;
            doors++;
        }
    }
    for (int i = 0; i < en; i++) {
        if ((rng() % 100) < 12) wall_[edges[i].wr][edges[i].wc] = false;
    }

    ensureConnectivity();
}

inline void Maze::ensureConnectivity() {
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};
    static int comp[ROWS][COLS];
    memset(comp, -1, sizeof(comp));
    static int qc[ROWS * COLS], qr[ROWS * COLS];
    int cid = 0;

    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            if (!mask_[r][c]) continue;
            if (wall_[r][c] || comp[r][c] != -1) continue;
            int head = 0, tail = 0;
            qc[tail] = c; qr[tail] = r; tail++;
            comp[r][c] = cid;
            while (head < tail) {
                int cc = qc[head], rr = qr[head]; head++;
                for (int k = 0; k < 4; k++) {
                    int nc = cc + dc[k], nr = rr + dr[k];
                    if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
                    if (!mask_[nr][nc]) continue;
                    if (wall_[nr][nc]) continue;
                    if (!mask_[(rr + nr) / 2][(cc + nc) / 2]) continue;
                    if (wall_[(rr + nr) / 2][(cc + nc) / 2]) continue;
                    if (comp[nr][nc] != -1) continue;
                    comp[nr][nc] = cid;
                    qc[tail] = nc; qr[tail] = nr; tail++;
                }
            }
            cid++;
        }
    }

    if (cid == 0) return;
    int start_cid = comp[start_row_][start_col_];
    if (start_cid < 0) {
        for (int r = 1; r < ROWS - 1; r += 2) {
            bool found = false;
            for (int c = 1; c < COLS - 1; c += 2) {
                if (mask_[r][c] && !wall_[r][c] && comp[r][c] >= 0) {
                    start_col_ = c; start_row_ = r;
                    player_col_ = c; player_row_ = r;
                    start_cid = comp[r][c];
                    found = true; break;
                }
            }
            if (found) break;
        }
        if (start_cid < 0) return;
    }

    for (int id = 0; id < cid; id++) {
        if (id == start_cid) continue;
        int c1 = -1, r1 = -1, c2 = -1, r2 = -1;
        for (int r = 1; r < ROWS - 1 && c1 < 0; r += 2)
            for (int c = 1; c < COLS - 1; c += 2)
                if (comp[r][c] == id) { c1 = c; r1 = r; break; }
        for (int r = 1; r < ROWS - 1 && c2 < 0; r += 2)
            for (int c = 1; c < COLS - 1; c += 2)
                if (comp[r][c] == start_cid) { c2 = c; r2 = r; break; }
        if (c1 < 0 || c2 < 0) continue;

        int cc = c1, rr = r1;
        while (cc != c2) {
            int step = (c2 > cc) ? 2 : -2;
            int nc = cc + step;
            if (nc <= 0 || nc >= COLS - 1) break;
            if (!mask_[rr][nc] || !mask_[rr][cc + step / 2]) break;
            wall_[rr][cc + step / 2] = false;
            wall_[rr][nc] = false;
            cc = nc;
        }
        while (rr != r2) {
            int step = (r2 > rr) ? 2 : -2;
            int nr = rr + step;
            if (nr <= 0 || nr >= ROWS - 1) break;
            if (!mask_[nr][cc] || !mask_[rr + step / 2][cc]) break;
            wall_[rr + step / 2][cc] = false;
            wall_[nr][cc] = false;
            rr = nr;
        }
    }
}


inline void Maze::genVerticalSidewinder() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;

    for (int c = 1; c < COLS - 1; c += 2) {
        int run_start = 1;
        bool at_west = (c == 1);
        for (int r = 1; r < ROWS - 1; r += 2) {
            bool at_south = (r + 2 >= ROWS - 1);
            bool carve_south = false;
            if (!at_south)
                carve_south = at_west ? true : ((rng() & 1u) == 0);
            if (carve_south) {
                wall_[r + 1][c] = false;
            } else {
                int run_len = (r - run_start) / 2 + 1;
                int pick = run_start + 2 * (int)(rng() % (unsigned)run_len);
                if (!at_west) wall_[pick][c - 1] = false;
                run_start = r + 2;
            }
        }
    }
}

inline void Maze::genGrowingTreeOldest() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    struct Cell { int c, r; };
    Cell active[COLS * ROWS];
    int an = 0;
    bool in_maze[ROWS][COLS] = {};
    in_maze[start_row_][start_col_] = true;
    active[an++] = {start_col_, start_row_};
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};
    while (an > 0) {
        Cell cur = active[0];
        int nbrs[4]; int nn = 0;
        for (int k = 0; k < 4; k++) {
            int nc = cur.c + dc[k], nr = cur.r + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc])
                nbrs[nn++] = k;
        }
        if (nn == 0) {
            for (int i = 1; i < an; i++) active[i - 1] = active[i];
            an--;
            continue;
        }
        int k = nbrs[(int)(rng() % (unsigned)nn)];
        int nc = cur.c + dc[k], nr = cur.r + dr[k];
        in_maze[nr][nc] = true;
        wall_[(cur.r + nr) / 2][(cur.c + nc) / 2] = false;
        active[an++] = {nc, nr};
    }
}

inline void Maze::genGrowingTreeMixed() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    struct Cell { int c, r; };
    Cell active[COLS * ROWS];
    int an = 0;
    bool in_maze[ROWS][COLS] = {};
    in_maze[start_row_][start_col_] = true;
    active[an++] = {start_col_, start_row_};
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};
    while (an > 0) {
        int idx = ((rng() & 1u) == 0) ? 0 : (an - 1);
        Cell cur = active[idx];
        int nbrs[4]; int nn = 0;
        for (int k = 0; k < 4; k++) {
            int nc = cur.c + dc[k], nr = cur.r + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc])
                nbrs[nn++] = k;
        }
        if (nn == 0) {
            active[idx] = active[an - 1];
            an--;
            continue;
        }
        int k = nbrs[(int)(rng() % (unsigned)nn)];
        int nc = cur.c + dc[k], nr = cur.r + dr[k];
        in_maze[nr][nc] = true;
        wall_[(cur.r + nr) / 2][(cur.c + nc) / 2] = false;
        active[an++] = {nc, nr};
    }
}

inline void Maze::genComb() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            if (c + 2 < COLS - 1) wall_[r][c + 1] = false;
        }
    }
    for (int r = 2; r < ROWS - 1; r += 2) {
        int doors = 2 + (int)(rng() % 3);
        for (int d = 0; d < doors; d++) {
            int W = (COLS - 1) / 2;
            int cw = (int)(rng() % (unsigned)W);
            wall_[r][2 * cw + 1] = false;
        }
    }
}


inline void Maze::genCircularTheta() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    int dir = 0;
    bool first = true;
    for (int k = 0; ; k++) {
        int c0 = 1 + 2 * k, r0 = 1 + 2 * k;
        int c1 = COLS - 2 - 2 * k, r1 = ROWS - 2 - 2 * k;
        if (c0 > c1 || r0 > r1) break;
        for (int c = c0; c < c1; c += 2) wall_[r0][c + 1] = false;
        for (int r = r0; r < r1; r += 2) wall_[r + 1][c1] = false;
        for (int c = c1; c > c0; c -= 2) wall_[r1][c - 1] = false;
        for (int r = r1; r > r0; r -= 2) wall_[r - 1][c0] = false;
        if (!first) {
            if (dir == 0) {
                int n = (c1 - c0) / 2 + 1;
                if (n > 0) { int c = c0 + 2 * (int)(rng() % (unsigned)n); wall_[r0 - 1][c] = false; }
            } else if (dir == 1) {
                int n = (r1 - r0) / 2 + 1;
                if (n > 0) { int r = r0 + 2 * (int)(rng() % (unsigned)n); wall_[r][c1 + 1] = false; }
            } else if (dir == 2) {
                int n = (c1 - c0) / 2 + 1;
                if (n > 0) { int c = c0 + 2 * (int)(rng() % (unsigned)n); wall_[r1 + 1][c] = false; }
            } else {
                int n = (r1 - r0) / 2 + 1;
                if (n > 0) { int r = r0 + 2 * (int)(rng() % (unsigned)n); wall_[r][c0 - 1] = false; }
            }
            dir = (dir + 1) % 4;
        }
        first = false;
    }
    ensureConnectivity();
}

inline void Maze::genSerpentine() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 2; c += 2) wall_[r][c + 1] = false;
        if (r + 2 < ROWS - 1) {
            bool go_right = (((r - 1) / 2) % 2 == 0);
            int cc = go_right ? (COLS - 2) : 1;
            wall_[r + 1][cc] = false;
        }
    }
    int extra = 10 + (int)(rng() % 11);
    for (int i = 0; i < extra; i++) {
        int r = 2 * (int)(rng() % ((ROWS - 1) / 2)) + 1;
        int c = 2 * (int)(rng() % ((COLS - 1) / 2)) + 1;
        if (r + 1 < ROWS - 1 && wall_[r + 1][c]) wall_[r + 1][c] = false;
    }
}

inline void Maze::mondrianSplit(int c0, int r0, int c1, int r1) {
    int w = (c1 - c0) / 2 + 1;
    int h = (r1 - r0) / 2 + 1;
    if (w < 2 && h < 2) return;
    bool horizontal;
    if (w > h * 2) horizontal = false;
    else if (h > w * 2) horizontal = true;
    else horizontal = (rng() & 1) != 0;
    if (!horizontal) {
        int max_w = w - 1;
        if (max_w < 1) return;
        int split_w = 1 + (int)(rng() % (unsigned)max_w);
        int cw = c0 + 2 * split_w - 1;
        if (cw <= c0 || cw >= c1) return;
        for (int r = r0; r <= r1; r++) wall_[r][cw] = true;
        int door_r = r0 + 2 * (int)(rng() % (unsigned)h);
        if (door_r <= r1) wall_[door_r][cw] = false;
        mondrianSplit(c0, r0, cw - 1, r1);
        mondrianSplit(cw + 1, r0, c1, r1);
    } else {
        int max_h = h - 1;
        if (max_h < 1) return;
        int split_h = 1 + (int)(rng() % (unsigned)max_h);
        int rw = r0 + 2 * split_h - 1;
        if (rw <= r0 || rw >= r1) return;
        for (int c = c0; c <= c1; c++) wall_[rw][c] = true;
        int door_c = c0 + 2 * (int)(rng() % (unsigned)w);
        if (door_c <= c1) wall_[rw][door_c] = false;
        mondrianSplit(c0, r0, c1, rw - 1);
        mondrianSplit(c0, rw + 1, c1, r1);
    }
}

inline void Maze::genMondrian() {
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            wall_[r][c] = false;
    mondrianSplit(1, 1, COLS - 2, ROWS - 2);
}

inline void Maze::genSymmetricMirror() {
    int mid_col = (COLS - 1) / 2;
    if (mid_col % 2 == 0) mid_col++;
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c <= mid_col; c += 2)
            wall_[r][c] = false;
    struct Cell { int c, r; };
    Cell stack[1024];
    int sp = 0;
    stack[sp++] = {1, 1};
    wall_[1][1] = false;
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};
    while (sp > 0) {
        Cell cur = stack[sp - 1];
        int dirs[4] = {0, 1, 2, 3};
        for (int i = 3; i > 0; i--) {
            int j = (int)(rng() % (unsigned)(i + 1));
            int t = dirs[i]; dirs[i] = dirs[j]; dirs[j] = t;
        }
        bool moved = false;
        for (int k = 0; k < 4; k++) {
            int d = dirs[k];
            int nc = cur.c + dc[d], nr = cur.r + dr[d];
            if (nc > 0 && nc <= mid_col && nr > 0 && nr < ROWS - 1 && wall_[nr][nc]) {
                wall_[cur.r + dr[d] / 2][cur.c + dc[d] / 2] = false;
                wall_[nr][nc] = false;
                stack[sp++] = {nc, nr};
                moved = true;
                break;
            }
        }
        if (!moved) sp--;
    }
    for (int r = 1; r < ROWS - 1; r++) {
        for (int c = 1; c < mid_col; c++) {
            int mc = 2 * mid_col - c;
            if (mc >= COLS - 1) continue;
            wall_[r][mc] = wall_[r][c];
        }
    }
}


inline void Maze::genMultiStartPrim() {
    bool in_maze[ROWS][COLS] = {};
    struct Edge { int c1, r1, c2, r2; };
    Edge frontier[ROWS * COLS];
    int fn = 0;
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};
    int W = (COLS - 1) / 2, H = (ROWS - 1) / 2;

    // Start as seed 0
    in_maze[start_row_][start_col_] = true;
    wall_[start_row_][start_col_] = false;
    for (int k = 0; k < 4; k++) {
        int nc = start_col_ + dc[k], nr = start_row_ + dr[k];
        if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc])
            frontier[fn++] = {start_col_, start_row_, nc, nr};
    }

    // 3-5 additional seeds
    int n_seeds = 4 + (int)(rng() % 3);
    for (int s = 1; s < n_seeds; s++) {
        int c = 2 * (int)(rng() % (unsigned)W) + 1;
        int r = 2 * (int)(rng() % (unsigned)H) + 1;
        if (in_maze[r][c]) continue;
        in_maze[r][c] = true;
        wall_[r][c] = false;
        for (int k = 0; k < 4; k++) {
            int nc = c + dc[k], nr = r + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc])
                frontier[fn++] = {c, r, nc, nr};
        }
    }

    while (fn > 0) {
        int idx = (int)(rng() % (unsigned)fn);
        Edge e = frontier[idx];
        frontier[idx] = frontier[--fn];
        if (in_maze[e.r2][e.c2]) continue;
        in_maze[e.r2][e.c2] = true;
        wall_[e.r2][e.c2] = false;
        wall_[(e.r1 + e.r2) / 2][(e.c1 + e.c2) / 2] = false;
        for (int k = 0; k < 4; k++) {
            int nc = e.c2 + dc[k], nr = e.r2 + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 && !in_maze[nr][nc])
                frontier[fn++] = {e.c2, e.r2, nc, nr};
        }
    }
    ensureConnectivity();
}

inline void Maze::genMultiStartPrimSeeds(int n, const int* cs, const int* rs) {
    bool in_maze[ROWS][COLS] = {};
    struct Edge { int c1, r1, c2, r2; };
    Edge frontier[ROWS * COLS];
    int fn = 0;
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    auto addSeed = [&](int c, int r) {
        if (c <= 0 || c >= COLS - 1 || r <= 0 || r >= ROWS - 1) return;
        if (!mask_[r][c]) return;
        if (in_maze[r][c]) return;
        in_maze[r][c] = true;
        wall_[r][c] = false;
        for (int k = 0; k < 4; k++) {
            int nc = c + dc[k], nr = r + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 &&
                !in_maze[nr][nc] && mask_[nr][nc])
                frontier[fn++] = {c, r, nc, nr};
        }
    };

    for (int i = 0; i < n; i++) addSeed(cs[i], rs[i]);
    if (fn == 0) { genMultiStartPrim(); return; }

    while (fn > 0) {
        int idx = (int)(rng() % (unsigned)fn);
        Edge e = frontier[idx];
        frontier[idx] = frontier[--fn];
        if (in_maze[e.r2][e.c2]) continue;
        if (!mask_[e.r2][e.c2]) continue;
        if (!mask_[(e.r1 + e.r2) / 2][(e.c1 + e.c2) / 2]) continue;
        in_maze[e.r2][e.c2] = true;
        wall_[e.r2][e.c2] = false;
        wall_[(e.r1 + e.r2) / 2][(e.c1 + e.c2) / 2] = false;
        for (int k = 0; k < 4; k++) {
            int nc = e.c2 + dc[k], nr = e.r2 + dr[k];
            if (nc > 0 && nc < COLS - 1 && nr > 0 && nr < ROWS - 1 &&
                !in_maze[nr][nc] && mask_[nr][nc])
                frontier[fn++] = {e.c2, e.r2, nc, nr};
        }
    }
    ensureConnectivity();
}

inline void Maze::forceCenterBridge() {
    int cy = (ROWS - 1) / 2;
    int cx = (COLS - 1) / 2;
    if (!mask_[cy][cx]) return;
    bridge_[cy][cx] = true;
    wall_[cy][cx] = false;
    if (cy - 1 >= 0) wall_[cy - 1][cx] = false;
    if (cy + 1 < ROWS) wall_[cy + 1][cx] = false;
    if (cx - 1 >= 0) wall_[cy][cx - 1] = false;
    if (cx + 1 < COLS) wall_[cy][cx + 1] = false;
    if (cy - 2 >= 0) wall_[cy - 2][cx] = false;
    if (cy + 2 < ROWS) wall_[cy + 2][cx] = false;
    if (cx - 2 >= 0) wall_[cy][cx - 2] = false;
    if (cx + 2 < COLS) wall_[cy][cx + 2] = false;

    if (start_col_ == cx && start_row_ == cy) {
        for (int r = 1; r < ROWS - 1; r += 2) {
            bool moved = false;
            for (int c = 1; c < COLS - 1; c += 2) {
                if (mask_[r][c] && !bridge_[r][c] && (c != cx || r != cy)) {
                    start_col_ = c; start_row_ = r;
                    player_col_ = c; player_row_ = r;
                    moved = true;
                    break;
                }
            }
            if (moved) break;
        }
    }
}

inline void Maze::genArchipelago() {
    const int N_ISLANDS = 6 + (int)(rng() % 3);
    int W = (COLS - 1) / 2, H = (ROWS - 1) / 2;
    int ic[8], ir[8];
    ic[0] = (start_col_ - 1) / 2;
    ir[0] = (start_row_ - 1) / 2;
    for (int i = 1; i < N_ISLANDS; i++) {
        ic[i] = (int)(rng() % (unsigned)W);
        ir[i] = (int)(rng() % (unsigned)H);
    }

    static int reg[ROWS][COLS];
    for (int r = 0; r < H; r++) {
        for (int c = 0; c < W; c++) {
            int best = 0, bd = 1000000;
            for (int i = 0; i < N_ISLANDS; i++) {
                int d = abs(c - ic[i]) + abs(r - ir[i]);
                if (d < bd) { bd = d; best = i; }
            }
            reg[2 * r + 1][2 * c + 1] = best;
        }
    }

    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            int g = reg[r][c];
            int dx = c - (2 * ic[g] + 1);
            int dy = r - (2 * ir[g] + 1);
            int manh = abs(dx) + abs(dy);
            if (manh <= 4) wall_[r][c] = false;
        }
    }
    ensureConnectivity();
}

inline void Maze::genChamberedTree() {
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    int cc[64], cr[64], cn = 0;
    for (int r = 3; r < ROWS - 3; r += 8) {
        for (int c = 3; c < COLS - 3; c += 8) {
            if (cn < 64) { cc[cn] = c; cr[cn] = r; cn++; }
        }
    }
    if (cn == 0) { genDFS(); return; }

    for (int i = 0; i < cn; i++) {
        for (int dr2 = -1; dr2 <= 1; dr2++) {
            for (int dc2 = -1; dc2 <= 1; dc2++) {
                int rr = cr[i] + dr2, rcr = cc[i] + dc2;
                if (rr > 0 && rr < ROWS - 1 && rcr > 0 && rcr < COLS - 1)
                    wall_[rr][rcr] = false;
            }
        }
    }

    bool connected[64] = {};
    connected[0] = true;
    int edges_added = 0;
    while (edges_added < cn - 1) {
        int bi = -1, bj = -1, bd = 1000000;
        for (int i = 0; i < cn; i++) {
            if (!connected[i]) continue;
            for (int j = 0; j < cn; j++) {
                if (connected[j]) continue;
                int d = abs(cc[i] - cc[j]) + abs(cr[i] - cr[j]);
                if (d < bd) { bd = d; bi = i; bj = j; }
            }
        }
        if (bi < 0 || bj < 0) break;
        int c1 = cc[bi], r1 = cr[bi];
        int c2 = cc[bj], r2 = cr[bj];
        int cur_c = c1, cur_r = r1;
        while (cur_c != c2) {
            cur_c += (c2 > cur_c) ? 1 : -1;
            wall_[cur_r][cur_c] = false;
        }
        while (cur_r != r2) {
            cur_r += (r2 > cur_r) ? 1 : -1;
            wall_[cur_r][cur_c] = false;
        }
        connected[bj] = true;
        edges_added++;
    }

    wall_[start_row_][start_col_] = false;
    ensureConnectivity();
}

inline void Maze::genBridgedBraid() {
    genBraid();

    int bridges = 0;
    int attempts = 0;
    int W = (COLS - 1) / 2, H = (ROWS - 1) / 2;
    while (bridges < 12 && attempts < 500) {
        attempts++;
        int c = 2 * (int)(rng() % (unsigned)W) + 1;
        int r = 2 * (int)(rng() % (unsigned)H) + 1;
        if (wall_[r][c] || bridge_[r][c]) continue;
        if (c == start_col_ && r == start_row_) continue;
        if (c == key_col_ && r == key_row_) continue;
        if (c == exit_col_ && r == exit_row_) continue;
        if (r - 2 < 1 || r + 2 > ROWS - 2 || c - 2 < 1 || c + 2 > COLS - 2) continue;

        wall_[r - 1][c] = false;
        wall_[r + 1][c] = false;
        wall_[r][c - 1] = false;
        wall_[r][c + 1] = false;
        wall_[r - 2][c] = false;
        wall_[r + 2][c] = false;
        wall_[r][c - 2] = false;
        wall_[r][c + 2] = false;
        bridge_[r][c] = true;
        bridges++;
    }
}


inline void Maze::computeShapeMask(int shape) {
    if (shape == 0) {
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++) mask_[r][c] = true;
        return;
    }
    int cx = (COLS - 1) / 2;
    int cy = (ROWS - 1) / 2;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            bool inside = true;
            if (shape == 1) {
                int dx = abs(c - cx);
                int dy = abs(r - cy);
                inside = (dx * 19 + dy * 39 <= 39 * 19);
            } else if (shape == 2) {
                float dx = (float)(c - cx) / 39.0f;
                float dy = (float)(r - cy) / 19.0f;
                inside = (dx * dx + dy * dy <= 1.0f);
            } else if (shape == 3) {
                int dx = abs(c - cx);
                int dy = abs(r - cy);
                inside = (dx >= 15 || dy >= 6);
            } else if (shape == 4) {
                int dx = abs(c - cx);
                inside = (dx * 19 <= r * 39);
            } else if (shape == 5) {
                float x = (float)(c - cx) / 39.0f;
                float y = (float)(cy - r) / 19.0f;
                float t = x * x + y * y - 1.0f;
                inside = (t * t * t - x * x * y * y * y <= 0.0f);
            } else if (shape == 6) {
                float dx = (float)(c - cx) / 39.0f;
                float dy = (float)(r - cy) / 19.0f;
                float theta = atan2f(dy, dx);
                float rad = sqrtf(dx * dx + dy * dy);
                float inner = 0.35f, outer = 0.95f;
                float phi = theta + 1.5707963f;
                float R = inner + (outer - inner) * (0.5f + 0.5f * cosf(5.0f * phi));
                inside = (rad <= R);
            } else if (shape == 7) {
                int dx = abs(c - cx);
                float width = (float)abs(r - cy) / 19.0f * 39.0f + 3.0f;
                inside = (dx <= width);
            } else if (shape == 8) {
                inside = (abs(r - cy) <= 3 || abs(c - cx) <= 3);
            } else if (shape == 9) {
                int dx = abs(c - cx);
                int dy = abs(r - cy);
                const int flat = 5;
                if (dy <= flat) inside = (dx <= 19);
                else {
                    int over = dy - flat;
                    int limit = 19 - over * 4;
                    inside = (dx <= limit);
                }
            } else if (shape == 10) {
                float dxf = (float)(c - cx) / 39.0f;
                float dyf = (float)(r - cy) / 19.0f;
                float rad = sqrtf(dxf * dxf + dyf * dyf);
                float theta = atan2f(dyf, dxf);
                if (theta < 0) theta += 6.2831853f;
                bool in_annulus = (rad >= 0.30f && rad <= 0.95f);
                bool in_gap = (theta > 1.2f && theta < 1.9f);
                inside = in_annulus && !in_gap;
            } else if (shape == 11) {
                int lc = c / 2;
                int lr = r / 2;
                int x = lc, y = lr;
                bool in_hole = false;
                for (int level = 0; level < 2; level++) {
                    if ((x % 3 == 1) && (y % 3 == 1)) { in_hole = true; break; }
                    x /= 3; y /= 3;
                }
                inside = !in_hole;
            }
            mask_[r][c] = inside;
        }
    }
}

inline void Maze::applyShape(int shape) {
    if (shape == 0) return;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (!mask_[r][c]) wall_[r][c] = true;

    if (!mask_[start_row_][start_col_]) {
        int cx = (COLS - 1) / 2;
        int cy = (ROWS - 1) / 2;
        bool found = false;
        if (mask_[cy][cx]) {
            start_col_ = cx; start_row_ = cy; found = true;
        }
        for (int r = 1; r < ROWS - 1 && !found; r += 2)
            for (int c = 1; c < COLS - 1 && !found; c += 2)
                if (mask_[r][c]) { start_col_ = c; start_row_ = r; found = true; }
        player_col_ = start_col_;
        player_row_ = start_row_;
    }
    wall_[start_row_][start_col_] = false;
    ensureConnectivity();
}

inline void Maze::addLoops(int count) {
    for (int n = 0; n < count; n++) {
        int cand_c[ROWS * COLS], cand_r[ROWS * COLS];
        int cn = 0;
        for (int r = 1; r < ROWS - 1; r++) {
            for (int c = 1; c < COLS - 1; c++) {
                if (!wall_[r][c]) continue;
                bool horiz = (r % 2 == 0 && c % 2 == 1 &&
                              !wall_[r - 1][c] && !wall_[r + 1][c]);
                bool vert  = (r % 2 == 1 && c % 2 == 0 &&
                              !wall_[r][c - 1] && !wall_[r][c + 1]);
                if (horiz || vert) {
                    cand_c[cn] = c;
                    cand_r[cn] = r;
                    cn++;
                }
            }
        }
        if (cn == 0) break;
        int idx = (int)(rng() % (unsigned)cn);
        wall_[cand_r[idx]][cand_c[idx]] = false;
    }
}

inline void Maze::placeKeyAndExit() {
    int fc[COLS * ROWS / 4], fr[COLS * ROWS / 4], n = 0;
    for (int r = 1; r < ROWS - 1; r += 2)
        for (int c = 1; c < COLS - 1; c += 2)
            if (!wall_[r][c] && !bridge_[r][c]) { fc[n] = c; fr[n] = r; n++; }
    if (n == 0) return;

    int maxd = 0;
    for (int i = 0; i < n; i++) {
        int d = abs(fc[i] - start_col_) + abs(fr[i] - start_row_);
        if (d > maxd) maxd = d;
    }
    int cand[COLS * ROWS / 4], cn = 0;
    for (int i = 0; i < n; i++) {
        if (fc[i] == start_col_ && fr[i] == start_row_) continue;
        int d = abs(fc[i] - start_col_) + abs(fr[i] - start_row_);
        if (d * 2 >= maxd) cand[cn++] = i;
    }
    if (cn == 0) {
        for (int i = 0; i < n; i++) {
            if (fc[i] == start_col_ && fr[i] == start_row_) continue;
            cand[cn++] = i;
        }
    }
    int pick = cand[(int)(rng() % (unsigned)cn)];
    key_col_ = fc[pick]; key_row_ = fr[pick];

    int maxd2 = 0;
    for (int i = 0; i < n; i++) {
        if (fc[i] == start_col_ && fr[i] == start_row_) continue;
        if (fc[i] == key_col_ && fr[i] == key_row_) continue;
        int d = abs(fc[i] - key_col_) + abs(fr[i] - key_row_);
        if (d > maxd2) maxd2 = d;
    }
    int cand2[COLS * ROWS / 4], cn2 = 0;
    for (int i = 0; i < n; i++) {
        if (fc[i] == start_col_ && fr[i] == start_row_) continue;
        if (fc[i] == key_col_ && fr[i] == key_row_) continue;
        int d = abs(fc[i] - key_col_) + abs(fr[i] - key_row_);
        if (d * 2 >= maxd2) cand2[cn2++] = i;
    }
    if (cn2 == 0) {
        for (int i = 0; i < n; i++) {
            if (fc[i] == start_col_ && fr[i] == start_row_) continue;
            if (fc[i] == key_col_ && fr[i] == key_row_) continue;
            cand2[cn2++] = i;
        }
    }
    int pick2 = cand2[(int)(rng() % (unsigned)cn2)];
    exit_col_ = fc[pick2]; exit_row_ = fr[pick2];

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) show_path_[r][c] = false;
}

inline void Maze::placeArtifacts() {
    for (int i = 0; i < ARTIFACTS; i++) { art_col_[i] = -1; art_row_[i] = -1; }

    int ec[COLS * ROWS / 4], er[COLS * ROWS / 4], en = 0;
    for (int r = 1; r < ROWS - 1; r += 2) {
        for (int c = 1; c < COLS - 1; c += 2) {
            if (wall_[r][c]) continue;
            if (bridge_[r][c]) continue;
            if (c == start_col_ && r == start_row_) continue;
            if (c == key_col_ && r == key_row_) continue;
            if (c == exit_col_ && r == exit_row_) continue;
            ec[en] = c; er[en] = r; en++;
        }
    }
    if (en == 0) return;

    for (int i = en - 1; i > 0; i--) {
        int j = (int)(rng() % (unsigned)(i + 1));
        int tc = ec[i]; ec[i] = ec[j]; ec[j] = tc;
        int tr = er[i]; er[i] = er[j]; er[j] = tr;
    }

    int placed = 0;
    for (int i = 0; i < en && placed < ARTIFACTS; i++) {
        art_col_[placed] = ec[i];
        art_row_[placed] = er[i];
        placed++;
    }
}

inline int Maze::bfsMark(int sc, int sr, int tc, int tr) {
    int prev_c[ROWS][COLS], prev_r[ROWS][COLS];
    bool vis[ROWS][COLS] = {};
    int qc[ROWS * COLS], qr[ROWS * COLS];
    int head = 0, tail = 0;
    qc[tail] = sc; qr[tail] = sr; tail++;
    vis[sr][sc] = true;

    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    while (head < tail) {
        int c = qc[head], r = qr[head]; head++;
        if (c == tc && r == tr) break;
        for (int k = 0; k < 4; k++) {
            int nc = c + dc[k], nr = r + dr[k];
            if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
            if (wall_[nr][nc]) continue;
            if (wall_[r + dr[k] / 2][c + dc[k] / 2]) continue;
            if (vis[nr][nc]) continue;
            vis[nr][nc] = true;
            prev_c[nr][nc] = c; prev_r[nr][nc] = r;
            qc[tail] = nc; qr[tail] = nr; tail++;
        }
    }
    if (!vis[tr][tc]) return -1;

    int dist = 0;
    int c = tc, r = tr;
    show_path_[r][c] = true;
    while (!(c == sc && r == sr)) {
        int pc = prev_c[r][c], pr = prev_r[r][c];
        show_path_[pr][pc] = true;
        show_path_[(r + pr) / 2][(c + pc) / 2] = true;
        c = pc; r = pr; dist++;
    }
    return dist;
}

inline int Maze::findStatePath(int sc, int sr, int start_mask, bool start_key, int start_dir) {
    constexpr int STATES = 256;
    static int dist[ROWS][COLS][STATES];
    static int parent[ROWS][COLS][STATES];
    static int q[ROWS * COLS * STATES];
    memset(dist, 0xFF, sizeof(dist));

    auto enc = [](int c, int r, int mask, int key, int dir) -> int {
        return ((c * ROWS + r) * STATES) + (mask | (key ? 32 : 0) | (dir << 6));
    };

    int start_st = start_mask | (start_key ? 32 : 0) | (start_dir << 6);
    int head = 0, tail = 0;
    dist[sr][sc][start_st] = 0;
    parent[sr][sc][start_st] = -1;
    q[tail++] = enc(sc, sr, start_mask, start_key, start_dir);

    int goal_c = -1, goal_r = -1, goal_st = -1;
    static const int ddx[4] = {0, 0, -1, 1};
    static const int ddy[4] = {-1, 1, 0, 0};

    while (head < tail) {
        int code = q[head++];
        int st = code % STATES;
        int cell = code / STATES;
        int r = cell % ROWS;
        int c = cell / ROWS;
        int mask = st & 31;
        int key = (st & 32) ? 1 : 0;
        int dir = (st >> 6) & 3;
        int d = dist[r][c][st];

        if (c == exit_col_ && r == exit_row_ && mask == ART_MASK_ALL && key == 1) {
            goal_c = c; goal_r = r; goal_st = st;
            break;
        }

        for (int k = 0; k < 4; k++) {
            int nc = c + 2 * ddx[k], nr = r + 2 * ddy[k];
            if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
            if (wall_[nr][nc]) continue;
            if (wall_[r + ddy[k]][c + ddx[k]]) continue;

            if (bridge_[r][c]) {
                if (!(k == dir || k == (dir ^ 1))) continue;
            }

            int nmask = mask;
            for (int i = 0; i < ARTIFACTS; i++)
                if (nc == art_col_[i] && nr == art_row_[i]) nmask |= (1 << i);
            int nkey = key || (nc == key_col_ && nr == key_row_);
            int ndir = bridge_[nr][nc] ? k : 0;
            int nst = nmask | (nkey ? 32 : 0) | (ndir << 6);

            if (dist[nr][nc][nst] == -1) {
                dist[nr][nc][nst] = d + 1;
                parent[nr][nc][nst] = code;
                q[tail++] = enc(nc, nr, nmask, nkey, ndir);
            }
        }
    }

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) show_path_[r][c] = false;

    if (goal_c < 0) return -1;

    int cur_c = goal_c, cur_r = goal_r, cur_st = goal_st;
    while (true) {
        show_path_[cur_r][cur_c] = true;
        if (cur_c == sc && cur_r == sr && cur_st == start_st) break;
        int pcode = parent[cur_r][cur_c][cur_st];
        if (pcode < 0) break;
        int pst = pcode % STATES;
        int pcell = pcode / STATES;
        int pr = pcell % ROWS;
        int pc = pcell / ROWS;
        show_path_[(cur_r + pr) / 2][(cur_c + pc) / 2] = true;
        cur_c = pc; cur_r = pr; cur_st = pst;
    }
    return dist[goal_r][goal_c][goal_st];
}

inline void Maze::computeOptimal() {
    int d = findStatePath(start_col_, start_row_, 0, false, 0);
    optimal_steps_ = (d >= 0) ? d : 0;
}

inline void Maze::computeHintPath() {
    int cur_dir = 0;
    if (last_dy_ == -1) cur_dir = 0;
    else if (last_dy_ == 1) cur_dir = 1;
    else if (last_dx_ == -1) cur_dir = 2;
    else if (last_dx_ == 1) cur_dir = 3;
    findStatePath(player_col_, player_row_, artifact_mask_, has_key_, cur_dir);
}
inline void Maze::toggleHint() {
    hint_active_ = !hint_active_;
    if (hint_active_) {
        used_help_ = true;
        computeHintPath();
    }
}

inline void Maze::restoreState(int steps, int art_mask, bool has_key, int pc, int pr, bool used_help) {
    steps_ = steps;
    artifact_mask_ = art_mask;
    has_key_ = has_key;
    player_col_ = pc;
    player_row_ = pr;
    used_help_ = used_help;
    last_dx_ = 0;
    last_dy_ = 0;
    hint_active_ = false;
}

inline bool Maze::tryMove(int ddx, int ddy) {
    int mc = player_col_ + ddx, mr = player_row_ + ddy;
    if (mc < 0 || mc >= COLS || mr < 0 || mr >= ROWS) return false;
    if (wall_[mr][mc]) return false;

    int nc = player_col_ + ddx * 2, nr = player_row_ + ddy * 2;
    if (nc < 0 || nc >= COLS || nr < 0 || nr >= ROWS) return false;
    if (wall_[nr][nc]) return false;

    if (bridge_[player_row_][player_col_] && (last_dx_ != 0 || last_dy_ != 0)) {
        bool straight = (ddx == last_dx_ && ddy == last_dy_);
        bool reverse  = (ddx == -last_dx_ && ddy == -last_dy_);
        if (!straight && !reverse) return false;
    }

    player_col_ = nc;
    player_row_ = nr;
    steps_++;

    if (bridge_[player_row_][player_col_]) { last_dx_ = ddx; last_dy_ = ddy; }
    else { last_dx_ = 0; last_dy_ = 0; }

    for (int i = 0; i < ARTIFACTS; i++) {
        if ((artifact_mask_ & (1 << i)) == 0 &&
            nc == art_col_[i] && nr == art_row_[i]) {
            artifact_mask_ |= (1 << i);
        }
    }
    if (!has_key_ && nc == key_col_ && nr == key_row_) has_key_ = true;
    if (hint_active_) computeHintPath();
    return true;
}

inline void Maze::render(TextRenderer& tr) const {
    const int oy = 1;

    if (hint_active_) {
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (show_path_[r][c] && !wall_[r][c])
                    tr.fillCell(c, oy + r, spec_.hint_floor);
    }

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (!wall_[r][c]) {
                if (bridge_[r][c])
                    tr.putChar(c, oy + r, '+', TextRenderer::YELLOW);
                else if (hint_active_ && show_path_[r][c])
                    tr.putChar(c, oy + r, '.', TextRenderer::BRIGHT_CYAN);
                else
                    tr.putChar(c, oy + r, ' ', TextRenderer::BLACK);
                continue;
            }
            uint8_t mask = 0;
            if (r > 0 && wall_[r - 1][c]) mask |= 1;
            if (r < ROWS - 1 && wall_[r + 1][c]) mask |= 2;
            if (c < COLS - 1 && wall_[r][c + 1]) mask |= 4;
            if (c > 0 && wall_[r][c - 1]) mask |= 8;
            tr.putBox(c, oy + r, mask, spec_.wall_color);
        }
    }

    static const char syms[ARTIFACTS] = {'*', 'o', '+', '&', '%'};
    for (int i = 0; i < ARTIFACTS; i++) {
        if ((artifact_mask_ & (1 << i)) == 0 && art_col_[i] >= 0)
            tr.putChar(art_col_[i], oy + art_row_[i], syms[i], spec_.art_colors[i]);
    }

    if (!has_key_) tr.putChar(key_col_, oy + key_row_, '$', spec_.key_color);
    tr.putChar(exit_col_, oy + exit_row_, 'X', spec_.exit_color);
    tr.putChar(player_col_, oy + player_row_, '@', spec_.player_color);
}
