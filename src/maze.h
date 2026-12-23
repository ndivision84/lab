#pragma once
#include "text_renderer.h"
#include "levels/level.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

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
    void placeKeyAndExit();
    void placeArtifacts();
    void computeOptimal();
    void computeHintPath();
    int  findStatePath(int sc, int sr, int start_mask, bool start_key);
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
        }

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

    switch (spec.algo) {
        case 1: genPrim(); break;
        case 2: genKruskal(); break;
        case 3: genSidewinder(); break;
        case 4: genGrowingTree(); break;
        case 5: genAldousBroder(); break;
        case 6: genWilson(); break;
        case 7: genBraid(); break;
        case 8: genRooms(); break;
        default: genDFS(); break;
    }

    for (int c = 0; c < COLS; c++) { wall_[0][c] = true; wall_[ROWS - 1][c] = true; }
    for (int r = 0; r < ROWS; r++) { wall_[r][0] = true; wall_[r][COLS - 1] = true; }

    addLoops(loops_);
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
            if (!wall_[r][c]) { fc[n] = c; fr[n] = r; n++; }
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

inline int Maze::findStatePath(int sc, int sr, int start_mask, bool start_key) {
    constexpr int STATES = 64;
    static int dist[ROWS][COLS][STATES];
    static int parent[ROWS][COLS][STATES];
    static int q[ROWS * COLS * STATES];
    memset(dist, 0xFF, sizeof(dist));

    auto enc = [](int c, int r, int mask, int key) -> int {
        return ((c * ROWS + r) * STATES) + (mask | (key ? 32 : 0));
    };

    int start_st = start_mask | (start_key ? 32 : 0);
    int head = 0, tail = 0;
    dist[sr][sc][start_st] = 0;
    parent[sr][sc][start_st] = -1;
    q[tail++] = enc(sc, sr, start_mask, start_key);

    int goal_c = -1, goal_r = -1, goal_st = -1;
    static const int dc[4] = {0, 2, 0, -2};
    static const int dr[4] = {-2, 0, 2, 0};

    while (head < tail) {
        int code = q[head++];
        int st = code % STATES;
        int cell = code / STATES;
        int r = cell % ROWS;
        int c = cell / ROWS;
        int mask = st & 31;
        int key = (st & 32) ? 1 : 0;
        int d = dist[r][c][st];

        if (c == exit_col_ && r == exit_row_ && mask == ART_MASK_ALL && key == 1) {
            goal_c = c; goal_r = r; goal_st = st;
            break;
        }

        for (int k = 0; k < 4; k++) {
            int nc = c + dc[k], nr = r + dr[k];
            if (nc <= 0 || nc >= COLS - 1 || nr <= 0 || nr >= ROWS - 1) continue;
            if (wall_[nr][nc]) continue;
            if (wall_[r + dr[k] / 2][c + dc[k] / 2]) continue;

            int nmask = mask;
            for (int i = 0; i < ARTIFACTS; i++)
                if (nc == art_col_[i] && nr == art_row_[i]) nmask |= (1 << i);
            int nkey = key || (nc == key_col_ && nr == key_row_);
            int nst = nmask | (nkey ? 32 : 0);

            if (dist[nr][nc][nst] == -1) {
                dist[nr][nc][nst] = d + 1;
                parent[nr][nc][nst] = code;
                q[tail++] = enc(nc, nr, nmask, nkey);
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
    int d = findStatePath(start_col_, start_row_, 0, false);
    optimal_steps_ = (d >= 0) ? d : 0;
}

inline void Maze::computeHintPath() {
    findStatePath(player_col_, player_row_, artifact_mask_, has_key_);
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
    hint_active_ = false;
}

inline bool Maze::tryMove(int ddx, int ddy) {
    int mc = player_col_ + ddx, mr = player_row_ + ddy;
    if (mc < 0 || mc >= COLS || mr < 0 || mr >= ROWS) return false;
    if (wall_[mr][mc]) return false;

    int nc = player_col_ + ddx * 2, nr = player_row_ + ddy * 2;
    if (nc < 0 || nc >= COLS || nr < 0 || nr >= ROWS) return false;
    if (wall_[nr][nc]) return false;

    player_col_ = nc;
    player_row_ = nr;
    steps_++;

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
                if (hint_active_ && show_path_[r][c])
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
