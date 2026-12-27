// SPDX-License-Identifier: CC-BY-NC-SA-4.0
// Copyright (c) 2025 Nordic Division

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "text_renderer.h"
#include "maze.h"
#include "utf8_conv.h"
#include "users.h"
#include "levels/level.h"

namespace {

constexpr int         kWindowWidth  = 960;
constexpr int         kWindowHeight = 640;
constexpr const char* kWindowTitle  = "Labirint";
constexpr const char* kVersion      = "0.18.10";
constexpr const char* kTopFile      = "top10.txt";
constexpr const char* kSavesDir     = "saves";
constexpr int         kMaxSelectableLevel = 99;

enum class GameState {
    TITLE, INTRO, PLAYING, PAUSED, LEVEL_COMPLETE,
    QUIT_CONFIRM, SAVE_NAME, LOAD_LIST, LEVEL_MAP, PROFILES
};

struct Record {
    std::string rating;
    int level = 1;
    int time_sec = 0;
    int steps = 0;
    std::string name;
};

struct SaveData {
    std::string player_name;
    int level = 1;
    uint32_t seed_base = 0xCAFEBABEu;
    bool timer_on = true;
    Uint64 time_ms = 0;
    int steps = 0;
    int artifacts_mask = 0;
    bool has_key = false;
    int pos_c = 1;
    int pos_r = 1;
    bool used_help = false;
};

struct AppState {
    SDL_Window*   window   = nullptr;
    SDL_Renderer* renderer = nullptr;
    TextRenderer  text;
    Maze          maze;
    LevelSpec     level_spec;
    GameState     state    = GameState::TITLE;
    GameState     state_before_dialog = GameState::PLAYING;
    bool          show_top10 = false;
    bool          show_info = false;
    int           level    = 1;
    int           selected_level = 0;
    int           map_cursor_level = 0;
    std::string   hero_name = "Player1";
    Users         users;
    int           profile_sel = 0;
    bool          new_user_mode = false;
    std::string   new_user_input;
    std::string   profile_error;
    Uint64        play_ms = 0;
    Uint64        last_ticks = 0;
    bool          timer_on = true;
    bool          save_and_quit = false;
    std::string   save_input;
    std::string   save_error;
    std::vector<std::string> save_list;
    int           save_list_sel = 0;
    std::vector<Record> top10;
    int           lang = 0;
    int           style = 0;

};

// --- CRC32 + XOR + hex ---
const uint8_t kXorKey[16] = {
    0x5A, 0xA5, 0x3C, 0xC3, 0x69, 0x96, 0xF0, 0x0F,
    0x1E, 0xE1, 0x2D, 0xD2, 0x4B, 0xB4, 0x78, 0x87
};

uint32_t calcCrc32(const uint8_t* data, size_t len) {
    static uint32_t table[256];
    static bool inited = false;
    if (!inited) {
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++)
                c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        inited = true;
    }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++)
        c = table[(c ^ data[i]) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}

std::string toHex(const uint8_t* data, size_t len) {
    static const char* h = "0123456789abcdef";
    std::string out;
    out.reserve(len * 2);
    for (size_t i = 0; i < len; i++) {
        out.push_back(h[data[i] >> 4]);
        out.push_back(h[data[i] & 15]);
    }
    return out;
}

bool fromHex(const std::string& s, std::vector<uint8_t>& out) {
    if (s.size() % 2 != 0) return false;
    out.clear();
    out.reserve(s.size() / 2);
    auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (size_t i = 0; i < s.size(); i += 2) {
        int hi = nibble(s[i]), lo = nibble(s[i + 1]);
        if (hi < 0 || lo < 0) return false;
        out.push_back((uint8_t)((hi << 4) | lo));
    }
    return true;
}

bool saveGame(const SaveData& d, const std::string& name, std::string& error) {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
        "v=1|player=%s|level=%d|seed=%u|timer=%d|time_ms=%llu|steps=%d|art=%d|key=%d|pc=%d|pr=%d|help=%d",
        d.player_name.c_str(), d.level, (unsigned)d.seed_base,
        d.timer_on ? 1 : 0, (unsigned long long)d.time_ms,
        d.steps, d.artifacts_mask, d.has_key ? 1 : 0,
        d.pos_c, d.pos_r, d.used_help ? 1 : 0);
    std::string payload(buf);

    std::vector<uint8_t> xr(payload.size());
    for (size_t i = 0; i < payload.size(); i++)
        xr[i] = (uint8_t)payload[i] ^ kXorKey[i % sizeof(kXorKey)];
    uint32_t crc = calcCrc32(xr.data(), xr.size());

    std::error_code ec;
    std::filesystem::create_directories(kSavesDir, ec);

    std::string path = std::string(kSavesDir) + "/" + name + ".SAV";
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) { error = "cannot open file"; return false; }
    out << "#LABSAV1\n" << toHex(xr.data(), xr.size()) << "\n";
    char crcbuf[16];
    std::snprintf(crcbuf, sizeof(crcbuf), "%08x\n", crc);
    out << crcbuf;
    return true;
}

bool loadGame(SaveData& d, const std::string& name, std::string& error) {
    std::string path = std::string(kSavesDir) + "/" + name + ".SAV";
    std::ifstream in(path, std::ios::binary);
    if (!in) { error = "cannot open file"; return false; }
    std::string magic, hexline, crcline;
    std::getline(in, magic);
    std::getline(in, hexline);
    std::getline(in, crcline);
    if (magic != "#LABSAV1") { error = "bad magic"; return false; }

    std::vector<uint8_t> xr;
    if (!fromHex(hexline, xr)) { error = "bad hex"; return false; }
    uint32_t stored_crc = 0;
    if (std::sscanf(crcline.c_str(), "%x", &stored_crc) != 1) { error = "bad crc"; return false; }
    if (calcCrc32(xr.data(), xr.size()) != stored_crc) { error = "CRC mismatch (tampered)"; return false; }

    std::string payload(xr.size(), '\0');
    for (size_t i = 0; i < xr.size(); i++)
        payload[i] = (char)(xr[i] ^ kXorKey[i % sizeof(kXorKey)]);

    SaveData out;
    try {
        std::istringstream ss(payload);
        std::string tok;
        while (std::getline(ss, tok, '|')) {
            auto eq = tok.find('=');
            if (eq == std::string::npos) continue;
            std::string k = tok.substr(0, eq);
            std::string v = tok.substr(eq + 1);
            if (k == "player") out.player_name = v;
            else if (k == "level") out.level = std::stoi(v);
            else if (k == "seed") out.seed_base = (uint32_t)std::stoul(v);
            else if (k == "timer") out.timer_on = (std::stoi(v) != 0);
            else if (k == "time_ms") out.time_ms = std::stoull(v);
            else if (k == "steps") out.steps = std::stoi(v);
            else if (k == "art") out.artifacts_mask = std::stoi(v);
            else if (k == "key") out.has_key = (std::stoi(v) != 0);
            else if (k == "pc") out.pos_c = std::stoi(v);
            else if (k == "pr") out.pos_r = std::stoi(v);
            else if (k == "help") out.used_help = (std::stoi(v) != 0);
        }
    } catch (...) { error = "parse error"; return false; }
    d = out;
    return true;
}

std::vector<std::string> listSaves() {
    std::vector<std::string> out;
    std::error_code ec;
    if (!std::filesystem::exists(kSavesDir, ec)) return out;
    for (auto& p : std::filesystem::directory_iterator(kSavesDir, ec)) {
        if (p.path().extension() == ".SAV")
            out.push_back(p.path().stem().string());
    }
    std::sort(out.begin(), out.end());
    return out;
}

// --- Top10 ---
int ratingRank(const std::string& r) {
    if (r == "Super") return 3;
    if (r == "Normal") return 2;
    return 1;
}

void top10Sort(AppState* st);

void top10Load(AppState* st) {
    st->top10.clear();
    std::ifstream in(kTopFile);
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        Record rec;
        if (ss >> rec.rating >> rec.level >> rec.time_sec >> rec.steps >> rec.name)
            st->top10.push_back(rec);
    }
    top10Sort(st);
}

void top10Sort(AppState* st) {
    std::stable_sort(st->top10.begin(), st->top10.end(),
        [](const Record& a, const Record& b) {
            int ra = ratingRank(a.rating), rb = ratingRank(b.rating);
            if (ra != rb) return ra > rb;
            if (a.level != b.level) return a.level > b.level;
            if (a.time_sec != b.time_sec) {
                if (a.time_sec < 0) return false;
                if (b.time_sec < 0) return true;
                return a.time_sec < b.time_sec;
            }
            return a.steps < b.steps;
        });
    if (st->top10.size() > 10) st->top10.resize(10);
}

void top10Add(AppState* st, const Record& rec) {
    st->top10.push_back(rec);
    top10Sort(st);
    std::ofstream out(kTopFile, std::ios::trunc);
    for (const auto& r : st->top10)
        out << r.rating << ' ' << r.level << ' ' << r.time_sec << ' '
            << r.steps << ' ' << r.name << '\n';
}

// --- Drawing ---
void drawFrame(TextRenderer& tr) {
    for (int c = 1; c < 79; c++) {
        tr.putChar(c,  1, '=', TextRenderer::BLUE);
        tr.putChar(c, 38, '=', TextRenderer::BLUE);
    }
    for (int r = 2; r < 38; r++) {
        tr.putChar( 1, r, '|', TextRenderer::BLUE);
        tr.putChar(78, r, '|', TextRenderer::BLUE);
    }
    tr.putChar( 1,  1, '+', TextRenderer::BLUE);
    tr.putChar(78,  1, '+', TextRenderer::BLUE);
    tr.putChar( 1, 38, '+', TextRenderer::BLUE);
    tr.putChar(78, 38, '+', TextRenderer::BLUE);
}

struct DialogLine {
    const char* text;
    uint8_t color;
};

struct BoxDims {
    int x0, y0, w, h;
};

BoxDims drawDialog(TextRenderer& tr, int cx, int cy,
                   const DialogLine* lines, int n, uint8_t border) {
    int max_w = 0;
    for (int i = 0; i < n; i++) {
        int l = (int)std::strlen(lines[i].text);
        if (l > max_w) max_w = l;
    }
    int W = max_w + 4;
    int H = n + 2;
    int x0 = cx - W / 2;
    int y0 = cy - H / 2;
    if (x0 < 1) x0 = 1;
    if (y0 < 1) y0 = 1;
    if (x0 + W > 79) x0 = 79 - W;
    if (y0 + H > 39) y0 = 39 - H;

    for (int x = 0; x < W; x++) {
        int px = x0 + x;
        uint8_t top_m, bot_m;
        if (x == 0) { top_m = 2 | 4; bot_m = 1 | 4; }
        else if (x == W - 1) { top_m = 2 | 8; bot_m = 1 | 8; }
        else { top_m = 4 | 8; bot_m = 4 | 8; }
        tr.putBox(px, y0, top_m, border);
        tr.putBox(px, y0 + H - 1, bot_m, border);
    }
    for (int y = 1; y < H - 1; y++) {
        tr.putBox(x0, y0 + y, 1 | 2, border);
        tr.putBox(x0 + W - 1, y0 + y, 1 | 2, border);
    }

    for (int i = 0; i < n; i++) {
        int len = (int)std::strlen(lines[i].text);
        int col = x0 + (W - len) / 2;
        tr.print(col, y0 + 1 + i, lines[i].text, lines[i].color);
    }
    return {x0, y0, W, H};
}

void drawTopOverlay(TextRenderer& tr, const std::vector<Record>& items) {
    for (int r = 3; r <= 35; r++)
        for (int c = 8; c <= 71; c++)
            tr.fillCell(c, r, TextRenderer::BLACK);

    for (int c = 8; c <= 71; c++) {
        uint8_t m_top = 4 | 8;
        if (c == 8) m_top = 2 | 4;
        else if (c == 71) m_top = 2 | 8;
        tr.putBox(c, 4, m_top, TextRenderer::CYAN);

        uint8_t m_bot = 4 | 8;
        if (c == 8) m_bot = 1 | 4;
        else if (c == 71) m_bot = 1 | 8;
        tr.putBox(c, 35, m_bot, TextRenderer::CYAN);
    }
    for (int r = 5; r <= 34; r++) {
        tr.putBox(8, r, 1 | 2, TextRenderer::CYAN);
        tr.putBox(71, r, 1 | 2, TextRenderer::CYAN);
    }

    const char* title = " TOP 10 ";
    int tw = (int)std::strlen(title);
    int box_w = tw + 2;
    int tx0 = 8 + (64 - box_w) / 2;
    int tx1 = tx0 + box_w - 1;

    for (int c = tx0; c <= tx1; c++) {
        uint8_t m = 4 | 8;
        if (c == tx0) m = 2 | 4;
        else if (c == tx1) m = 2 | 8;
        tr.putBox(c, 3, m, TextRenderer::YELLOW);
    }
    for (int c = tx0; c <= tx1; c++) {
        uint8_t m = 4 | 8;
        if (c == tx0) m = 1 | 4;
        else if (c == tx1) m = 1 | 8;
        tr.putBox(c, 5, m, TextRenderer::YELLOW);
    }
    tr.putBox(tx0, 4, 1 | 2, TextRenderer::YELLOW);
    tr.putBox(tx1, 4, 1 | 2, TextRenderer::YELLOW);
    for (int c = tx0 + 1; c < tx1; c++)
        tr.fillCell(c, 4, TextRenderer::BLACK);
    tr.print(tx0 + 1, 4, title, TextRenderer::YELLOW);

    char header[81];
    std::snprintf(header, sizeof(header),
                  " %2s  %-10s  %3s  %-5s     %5s  %-6s",
                  "#", "NAME", "LVL", "TIME", "STEPS", "RATING");
    tr.print(12, 6, header, TextRenderer::LIGHT_GRAY);

    char line[81];
    for (int i = 0; i < 10; i++) {
        int row = 8 + i;
        if (i < (int)items.size()) {
            const auto& r = items[i];
            if (r.time_sec < 0) {
                std::snprintf(line, sizeof(line),
                              " %2d  %-10s  %3d  %-5s     %5d  %-6s",
                              i + 1, r.name.c_str(), r.level, "OFF",
                              r.steps, r.rating.c_str());
            } else {
                char tbuf[16];
                std::snprintf(tbuf, sizeof(tbuf), "%02d:%02d",
                              r.time_sec / 60, r.time_sec % 60);
                std::snprintf(line, sizeof(line),
                              " %2d  %-10s  %3d  %-5s     %5d  %-6s",
                              i + 1, r.name.c_str(), r.level, tbuf,
                              r.steps, r.rating.c_str());
            }
            uint8_t col = (r.rating == "Super") ? TextRenderer::BRIGHT_GREEN :
                          (r.rating == "Normal") ? TextRenderer::YELLOW : TextRenderer::RED;
            tr.print(12, row, line, col);
        } else {
            std::snprintf(line, sizeof(line), " %2d  ---", i + 1);
            tr.print(12, row, line, TextRenderer::DARK_GRAY);
        }
    }

    const char* foot = "[Press T or ESC to return]";
    tr.print(8 + (64 - (int)std::strlen(foot)) / 2, 33, foot, TextRenderer::DARK_GRAY);
}

void drawProfiles(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);
    const char* title = "USERS";
    st->text.print((80 - (int)std::strlen(title)) / 2, 4, title, TextRenderer::YELLOW);
    if (st->new_user_mode) {
        char il[80];
        std::snprintf(il, sizeof(il), "New user: [%-10s]", st->new_user_input.c_str());
        DialogLine ls[5]; int n = 0;
        ls[n++] = {il, TextRenderer::BRIGHT_CYAN};
        ls[n++] = {"", TextRenderer::LIGHT_GRAY};
        ls[n++] = {"ENTER: create   ESC: cancel", TextRenderer::LIGHT_GRAY};
        if (!st->profile_error.empty()) ls[n++] = {st->profile_error.c_str(), TextRenderer::BRIGHT_RED};
        drawDialog(st->text, 40, 18, ls, n, TextRenderer::CYAN);
        st->text.endFrame();
        return;
    }
    auto& us = st->users.all();
    for (int i = 0; i < (int)us.size() && i < 20; i++) {
        bool sel = (i == st->profile_sel);
        bool cur = (i == st->users.currentIndex());
        char line[64];
        std::snprintf(line, sizeof(line), "%s %s %-12s",
            sel ? ">>" : "  ", cur ? "*" : " ", us[i].name.c_str());
        uint8_t col = sel ? TextRenderer::BRIGHT_GREEN :
                      cur ? TextRenderer::BRIGHT_CYAN : TextRenderer::LIGHT_GRAY;
        st->text.print(20, 8 + i, line, col);
    }
    if (!st->profile_error.empty())
        st->text.print((80 - (int)st->profile_error.size()) / 2, 31,
                       st->profile_error.c_str(), TextRenderer::BRIGHT_RED);
    const char* h1 = "Up/Down: select   ENTER: use   [N] New   [D] Delete   [ESC] Back";
    st->text.print((80 - (int)std::strlen(h1)) / 2, 34, h1, TextRenderer::LIGHT_GRAY);
    st->text.endFrame();
}

void drawTitle(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    const char* art[] = {
        "  _       _   ____ ___ ____ ___ _   _ _____ ",
        " | |     / \\ | __ )_ _|  _ \\_ _| \\ | |_   _|",
        " | |    / _ \\|  _ \\| || |_) | ||  \\| | | |  ",
        " | |___/ ___ \\ |_) | ||  _ <| || |\\  | | |  ",
        " |_____/_/   \\_\\____/___|_| \\_\\___|_| \\_| |_|  ",
    };
    int max_w = 0;
    std::string trimmed[5];
    for (int i = 0; i < 5; i++) {
        trimmed[i] = art[i];
        while (!trimmed[i].empty() && trimmed[i].back() == ' ') trimmed[i].pop_back();
        if ((int)trimmed[i].size() > max_w) max_w = (int)trimmed[i].size();
    }
    int base_col = (80 - max_w) / 2;
    if (base_col < 1) base_col = 1;
    for (int i = 0; i < 5; i++)
        st->text.print(base_col, 7 + i, trimmed[i].c_str(), TextRenderer::BRIGHT_GREEN);

    const char* tagline = "Find the key. Reach the exit.";
    st->text.print((80 - (int)std::strlen(tagline)) / 2, 15, tagline, TextRenderer::LIGHT_GRAY);

    char name_line[64];
    std::snprintf(name_line, sizeof(name_line), " User: [ %-10s ]", st->hero_name.c_str());
    st->text.print((80 - (int)std::strlen(name_line)) / 2, 19, name_line, TextRenderer::BRIGHT_CYAN);

    char timer_line[64];
    std::snprintf(timer_line, sizeof(timer_line), " Timer: %s",
                  st->timer_on ? "ON " : "OFF");
    st->text.print((80 - (int)std::strlen(timer_line)) / 2, 22, timer_line, TextRenderer::LIGHT_GRAY);

    LevelSpec sel_spec = makeLevel(st->selected_level);
    char level_line[80];
    const char* tag = "";
    uint8_t level_col = TextRenderer::BRIGHT_GREEN;
    if (sel_spec.final) {
        if (st->users.isFinalUnlocked(st->selected_level)) {
            tag = " [OPEN]";
            level_col = TextRenderer::YELLOW;
        } else {
            tag = " [LOCKED]";
            level_col = TextRenderer::BRIGHT_RED;
        }
    }
    if (sel_spec.reserved) {
        tag = " [RESERVED]";
        level_col = TextRenderer::DARK_GRAY;
    } else if (st->users.isCompleted(st->selected_level)) {
        tag = " [DONE]";
        level_col = TextRenderer::BRIGHT_CYAN;
    }
    std::snprintf(level_line, sizeof(level_line), " Level: [ %d. %-30.30s%s ]",
                  st->selected_level, sel_spec.name.c_str(), tag);
    st->text.print((80 - (int)std::strlen(level_line)) / 2, 24, level_line, level_col);

    const char* level_hint = " Up/Down: select level";
    st->text.print((80 - (int)std::strlen(level_hint)) / 2, 25, level_hint, TextRenderer::DARK_GRAY);

    const char* prompt = "[ Press ENTER to begin ]";
    st->text.print((80 - (int)std::strlen(prompt)) / 2, 26, prompt, TextRenderer::YELLOW);

    const char* load_hint = "[L] Load  [M] Map  [U] Users  [Q] Quit";
    static const char* style_names[3] = { "CP437", "CP866", "PETSCII" };
    char style_line[64];
    std::snprintf(style_line, sizeof(style_line), "Style: %s  [F] cycle", style_names[st->style % 3]);
    st->text.print((80 - (int)std::strlen(style_line)) / 2, 31, style_line, TextRenderer::LIGHT_GRAY);
    st->text.print((80 - (int)std::strlen(load_hint)) / 2, 29, load_hint, TextRenderer::DARK_GRAY);

    char footer[64];
    std::snprintf(footer, sizeof(footer), "v%s   (c) Nordic Division", kVersion);
    st->text.print((80 - (int)std::strlen(footer)) / 2, 36, footer, TextRenderer::DARK_GRAY);

    st->text.endFrame();
}

void drawLevelMap(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    const char* title = "LEVEL MAP";
    st->text.print((80 - (int)std::strlen(title)) / 2, 4, title, TextRenderer::YELLOW);

    int x0 = 14;
    int y0 = 7;
    char line[64];

    int pos = 0;
    for (int c = 0; c < 10; c++) {
        line[pos++] = '+';
        for (int k = 0; k < 4; k++) line[pos++] = '-';
    }
    line[pos++] = '+';
    line[pos] = 0;
    st->text.print(x0, y0, line, TextRenderer::CYAN);

    for (int r = 0; r < 10; r++) {
        int y = y0 + 1 + r;
        for (int c = 0; c < 10; c++) {
            int lv = r * 10 + c;
            int x = x0 + c * 5;
            st->text.putChar(x, y, '|', TextRenderer::CYAN);

            char cell[5];
            std::snprintf(cell, sizeof(cell), " %02d ", lv);

            uint8_t color;
            bool is_final = (lv % 10 == 9);
            if (is_final) {
                color = st->users.isFinalUnlocked(lv)
                    ? TextRenderer::YELLOW
                    : TextRenderer::BRIGHT_RED;
            } else if (isReservedLevel(lv)) { color = TextRenderer::DARK_GRAY; } else if (st->users.isCompleted(lv)) {
                color = TextRenderer::BRIGHT_CYAN;
            } else {
                color = TextRenderer::BRIGHT_GREEN;
            }

            bool selected = (lv == st->map_cursor_level);
            if (selected) {
                uint8_t bg = color;
                for (int k = 0; k < 4; k++) st->text.fillCell(x + 1 + k, y, bg);
                for (int k = 0; k < 4; k++) st->text.putChar(x + 1 + k, y, cell[k], TextRenderer::BLACK);
            } else {
                for (int k = 0; k < 4; k++) st->text.putChar(x + 1 + k, y, cell[k], color);
            }
        }
        st->text.putChar(x0 + 50, y, '|', TextRenderer::CYAN);
    }

    st->text.print(x0, y0 + 11, line, TextRenderer::CYAN);

    const char* hint1 = "Arrows: move   ENTER: select   M/ESC: back";
    st->text.print((80 - (int)std::strlen(hint1)) / 2, y0 + 13, hint1, TextRenderer::LIGHT_GRAY);
    const char* legend = "green=avail  cyan=done  yellow=open  red=locked  gray=reserved/n/a";
    st->text.print((80 - (int)std::strlen(legend)) / 2, y0 + 15, legend, TextRenderer::DARK_GRAY);

    st->text.endFrame();
}

int printWrapped(TextRenderer& tr, int x, int y, int max_w, const char* text, uint8_t color);

void drawIntro(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    char l1[80];
    std::snprintf(l1, sizeof(l1), "LEVEL %d", st->level);
    st->text.print((80 - (int)std::strlen(l1)) / 2, 4, l1, TextRenderer::YELLOW);

    const char* name = st->level_spec.name.c_str();
    st->text.print((80 - (int)std::strlen(name)) / 2, 6, name, TextRenderer::BRIGHT_GREEN);

    if (st->level_spec.stub) {
        const char* cs;
        uint8_t cs_col;
        if (st->level_spec.reserved) {
            cs = "RESERVED - future manual level";
            cs_col = TextRenderer::DARK_GRAY;
        } else if (st->level_spec.final) {
            if (st->users.isFinalUnlocked(st->level)) {
                cs = "Unlocked - content coming soon";
                cs_col = TextRenderer::YELLOW;
            } else {
                cs = "LOCKED: complete this decade first";
                cs_col = TextRenderer::BRIGHT_RED;
            }
        } else {
            cs = "Coming soon";
            cs_col = TextRenderer::BRIGHT_CYAN;
        }
        st->text.print((80 - (int)std::strlen(cs)) / 2, 20, cs, cs_col);
        const char* ch = "ESC: back to title";
        st->text.print((80 - (int)std::strlen(ch)) / 2, 22, ch, TextRenderer::DARK_GRAY);
        st->text.endFrame();
        return;
    }

    int y = 9;
    if (!st->level_spec.intro_art.empty()) {
        std::string art = st->level_spec.intro_art;
        size_t pos = 0;
        while (pos <= art.size()) {
            size_t nl = art.find('\n', pos);
            std::string line = (nl == std::string::npos) ? art.substr(pos) : art.substr(pos, nl - pos);
            if (!line.empty()) {
                int x = (80 - (int)line.size()) / 2;
                if (x < 1) x = 1;
                st->text.print(x, y, line.c_str(), TextRenderer::BRIGHT_CYAN);
            }
            y++;
            if (nl == std::string::npos) break;
            pos = nl + 1;
        }
        y++;
    }

    if (!st->level_spec.intro_text.empty()) {
        y = printWrapped(st->text, 10, y, 60, st->level_spec.intro_text.c_str(), TextRenderer::LIGHT_GRAY);
        y++;
    }

    const char* ps = "Press SPACE to start";
    st->text.print((80 - (int)std::strlen(ps)) / 2, 34, ps, TextRenderer::YELLOW);

    st->text.endFrame();
}

int printWrapped(TextRenderer& tr, int x, int y, int max_w, const char* text, uint8_t color) {
    if (!text || !*text) return y;
    std::string line, word;
    const char* p = text;
    int cy = y;
    while (*p) {
        if (*p == ' ' || *p == '\n') {
            if (!word.empty()) {
                if ((int)line.size() + (line.empty() ? 0 : 1) + (int)word.size() > max_w) {
                    if (!line.empty()) { tr.print(x, cy, line.c_str(), color); cy++; }
                    line = word;
                } else {
                    if (!line.empty()) line += " ";
                    line += word;
                }
                word.clear();
            }
            if (*p == '\n' && !line.empty()) {
                tr.print(x, cy, line.c_str(), color);
                cy++;
                line.clear();
            }
        } else {
            word += *p;
        }
        p++;
    }
    if (!word.empty()) {
        if ((int)line.size() + (line.empty() ? 0 : 1) + (int)word.size() > max_w) {
            if (!line.empty()) { tr.print(x, cy, line.c_str(), color); cy++; }
            line = word;
        } else {
            if (!line.empty()) line += " ";
            line += word;
        }
    }
    if (!line.empty()) {
        tr.print(x, cy, line.c_str(), color);
        cy++;
    }
    return cy;
}

int printWrappedCp866(TextRenderer& tr, int x, int y, int max_w, const char* utf8, uint8_t color) {
    if (!utf8 || !*utf8) return y;
    std::string cp = utf8ToCp866(utf8);
    std::string line, word;
    auto flushWord = [&](int& cy) {
        if (word.empty()) return;
        if ((int)line.size() + (line.empty() ? 0 : 1) + (int)word.size() > max_w) {
            if (!line.empty()) {
                for (int i = 0; i < (int)line.size(); i++)
                    tr.putCharCP(x + i, cy, (uint16_t)(0x100 + (uint8_t)line[i]), color);
                cy++;
            }
            line = word;
        } else {
            if (!line.empty()) line += " ";
            line += word;
        }
        word.clear();
    };
    int cy = y;
    for (size_t i = 0; i < cp.size(); i++) {
        char c = cp[i];
        if (c == ' ' || c == '\n') {
            flushWord(cy);
            if (c == '\n' && !line.empty()) {
                for (int j = 0; j < (int)line.size(); j++)
                    tr.putCharCP(x + j, cy, (uint16_t)(0x100 + (uint8_t)line[j]), color);
                cy++;
                line.clear();
            }
        } else {
            word += c;
        }
    }
    flushWord(cy);
    if (!line.empty()) {
        for (int j = 0; j < (int)line.size(); j++)
            tr.putCharCP(x + j, cy, (uint16_t)(0x100 + (uint8_t)line[j]), color);
        cy++;
    }
    return cy;
}

void countSeries(Users& users, int series, int& done, int& total) {
    done = 0; total = 0;
    for (int id = 0; id < 100; id++) {
        if (id % 10 == 9 && id > 0) continue;
        LevelSpec sp = makeLevel(id);
        if (sp.series == series && series != 0) {
            total++;
            if (users.isCompleted(id)) done++;
        }
    }
}

void drawInfoOverlay(AppState* st) {
    const int X0 = 2, X1 = 77;
    const int Y0 = 8, Y1 = 33;

    for (int r = Y0; r <= Y1; r++)
        for (int c = X0; c <= X1; c++)
            st->text.fillCell(c, r, TextRenderer::BLACK);

    for (int c = X0; c <= X1; c++) {
        uint8_t mt_ = (c == X0) ? (2|4) : (c == X1) ? (2|8) : (4|8);
        uint8_t mb_ = (c == X0) ? (1|4) : (c == X1) ? (1|8) : (4|8);
        st->text.putBox(c, Y0, mt_, TextRenderer::BRIGHT_CYAN);
        st->text.putBox(c, Y1, mb_, TextRenderer::BRIGHT_CYAN);
    }
    for (int r = Y0 + 1; r < Y1; r++) {
        st->text.putBox(X0, r, 1|2, TextRenderer::BRIGHT_CYAN);
        st->text.putBox(X1, r, 1|2, TextRenderer::BRIGHT_CYAN);
    }

    int lang = st->lang;
    char tab[24];

    if (lang == 0) {
        std::snprintf(tab, sizeof(tab), " LEVEL %d ", st->level);
        int tw = (int)std::strlen(tab);
        st->text.print(X0 + (X1 - X0 - tw) / 2, Y0, tab, TextRenderer::YELLOW);
    } else {
        std::snprintf(tab, sizeof(tab), " УРОВЕНЬ %d ", st->level);
        int tw = (int)std::strlen(tab);
        st->text.printCp866(X0 + (X1 - X0 - tw) / 2, Y0, tab, TextRenderer::YELLOW);
    }

    const LevelSpec& sp = st->level_spec;
    int x = X0 + 3;
    int w = X1 - X0 - 6;
    int y = Y0 + 2;

    char nbuf[96];
    std::snprintf(nbuf, sizeof(nbuf), "%s", sp.name.c_str());
    st->text.print(x, y, nbuf, TextRenderer::WHITE);
    y++;

    if (sp.series != 0) {
        int done, total;
        countSeries(st->users, sp.series, done, total);
        char sbuf[96];
        if (lang == 0) {
            std::snprintf(sbuf, sizeof(sbuf), "Series: %s (%d/%d)",
                          seriesName(sp.series), done, total);
            st->text.print(x, y, sbuf, TextRenderer::BRIGHT_CYAN);
        } else {
            std::snprintf(sbuf, sizeof(sbuf), "Серия: %s (%d/%d)",
                          seriesNameRu(sp.series), done, total);
            st->text.printCp866(x, y, sbuf, TextRenderer::BRIGHT_CYAN);
        }
    }
    y += 2;

    char abuf[256];
    if (lang == 0) {
        std::snprintf(abuf, sizeof(abuf), "Algorithm: %s", sp.algo_name.c_str());
        st->text.print(x, y, abuf, TextRenderer::BRIGHT_GREEN);
    } else {
        std::snprintf(abuf, sizeof(abuf), "Алгоритм: %s", sp.algo_name.c_str());
        st->text.printCp866(x, y, abuf, TextRenderer::BRIGHT_GREEN);
    }
    y += 2;

    if (lang == 0) {
        st->text.print(x, y, "Description:", TextRenderer::YELLOW);
        y++;
        y = printWrapped(st->text, x, y, w, sp.algo_desc.c_str(), TextRenderer::WHITE);
    } else {
        st->text.printCp866(x, y, "Описание:", TextRenderer::YELLOW);
        y++;
        const char* ru = algoDescRu(sp.algo);
        if (ru && ru[0])
            y = printWrappedCp866(st->text, x, y, w, ru, TextRenderer::WHITE);
        else
            y = printWrapped(st->text, x, y, w, sp.algo_desc.c_str(), TextRenderer::WHITE);
    }
    y++;

    if (!sp.algo_formula.empty()) {
        if (lang == 0) {
            st->text.print(x, y, "Formula:", TextRenderer::YELLOW);
        } else {
            st->text.printCp866(x, y, "Формула:", TextRenderer::YELLOW);
        }
        y++;
        y = printWrapped(st->text, x, y, w, sp.algo_formula.c_str(), TextRenderer::BRIGHT_CYAN);
    }

    if (lang == 0) {
        const char* footer = "[E*] English  [R] Russian  [i/ESC] Close";
        st->text.print(X0 + (X1 - X0 - (int)std::strlen(footer)) / 2, Y1 - 1, footer, TextRenderer::DARK_GRAY);
    } else {
        const char* footer = "[E] English  [R*] Russian  [i/ESC] Закрыть";
        st->text.printCp866(X0 + (X1 - X0 - (int)std::strlen(footer)) / 2, Y1 - 1, footer, TextRenderer::DARK_GRAY);
    }
}

void drawPlaying(AppState* st) {
    st->text.beginFrame();
    st->maze.render(st->text);

    char time_str[16];
    if (st->timer_on) {
        int sec = (int)(st->play_ms / 1000);
        std::snprintf(time_str, sizeof(time_str), "%02d:%02d", sec / 60, sec % 60);
    } else {
        std::snprintf(time_str, sizeof(time_str), "--:--");
    }

    char hud[81];
    std::snprintf(hud, sizeof(hud),
                  "L%d:%-15.15s A:%d/%d K:%c S:%d(%d) T:%s i:Info",
                  st->level, st->level_spec.name.c_str(),
                  st->maze.artifactsCollected(), st->maze.artifactsTotal(),
                  st->maze.isKeyActive() ? 'Y' : (st->maze.hasKey() ? 'I' : 'N'),
                  st->maze.steps(), st->maze.optimalSteps(),
                  time_str);
    st->text.print(0, 0, hud, TextRenderer::WHITE);

    if (st->show_top10) drawTopOverlay(st->text, st->top10);
    if (st->show_info) drawInfoOverlay(st);
    st->text.endFrame();
}

void drawPaused(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    DialogLine lines[] = {
        {"P A U S E", TextRenderer::YELLOW},
    };
    BoxDims box = drawDialog(st->text, 40, 20, lines, 1, TextRenderer::BRIGHT_CYAN);

    const char* line1 = "[P] Resume   [Q] Quit   [S] Save   [R] Reset";
    st->text.print((80 - (int)std::strlen(line1)) / 2, box.y0 + box.h + 2, line1, TextRenderer::LIGHT_GRAY);
    const char* line2 = "[ESC] Title";
    st->text.print((80 - (int)std::strlen(line2)) / 2, box.y0 + box.h + 3, line2, TextRenderer::DARK_GRAY);

    st->text.endFrame();
}

void drawComplete(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    int sec = (int)(st->play_ms / 1000);
    char m1[64], m2[64], m3[64], m4[64];
    std::snprintf(m1, sizeof(m1), "=== LEVEL COMPLETE ===  Rating: %s",
                  st->maze.rating());
    if (st->timer_on) {
        std::snprintf(m2, sizeof(m2), "Time %02d:%02d  Steps %d (opt %d)",
                      sec / 60, sec % 60, st->maze.steps(), st->maze.optimalSteps());
    } else {
        std::snprintf(m2, sizeof(m2), "Time OFF   Steps %d (opt %d)",
                      st->maze.steps(), st->maze.optimalSteps());
    }
    std::snprintf(m3, sizeof(m3), "ENTER: next  T: Top10  Q: quit  ESC: title");
    std::snprintf(m4, sizeof(m4), "Hero: %s", st->hero_name.c_str());

    bool series_collected = false;
    char sline[96];
    if (st->level_spec.series != 0) {
        int done, total;
        countSeries(st->users, st->level_spec.series, done, total);
        if (done == total && total > 0) {
            series_collected = true;
            if (st->lang == 0)
                std::snprintf(sline, sizeof(sline), "SERIES COLLECTED: %s (%d/%d)!",
                              seriesName(st->level_spec.series), done, total);
            else
                std::snprintf(sline, sizeof(sline), "СЕРИЯ СОБРАНА: %s (%d/%d)!",
                              seriesNameRu(st->level_spec.series), done, total);
        }
    }

    DialogLine lines[] = {
        {m1, TextRenderer::YELLOW},
        {m2, TextRenderer::WHITE},
        {m4, TextRenderer::BRIGHT_CYAN},
        {"", TextRenderer::LIGHT_GRAY},
        {m3, TextRenderer::DARK_GRAY},
    };
    drawDialog(st->text, 40, 20, lines, 5, TextRenderer::YELLOW);

    if (series_collected) {
        int sx = (80 - (int)std::strlen(sline)) / 2;
        if (st->lang == 0)
            st->text.print(sx, 26, sline, TextRenderer::YELLOW);
        else
            st->text.printCp866(sx, 26, sline, TextRenderer::YELLOW);
    }

    if (st->show_top10) drawTopOverlay(st->text, st->top10);
    st->text.endFrame();
}

void drawQuitConfirm(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    DialogLine lines[] = {
        {"Quit game?", TextRenderer::YELLOW},
        {"", TextRenderer::LIGHT_GRAY},
        {"[S] Save & Quit   [Q] Quit   [ESC] Cancel", TextRenderer::LIGHT_GRAY},
    };
    drawDialog(st->text, 40, 18, lines, 3, TextRenderer::YELLOW);

    st->text.endFrame();
}

void drawSaveName(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    char input_line[64];
    std::snprintf(input_line, sizeof(input_line), "Save as: [%-10s]", st->save_input.c_str());

    DialogLine lines[5];
    int n = 0;
    lines[n++] = {input_line, TextRenderer::BRIGHT_CYAN};
    lines[n++] = {"", TextRenderer::LIGHT_GRAY};
    lines[n++] = {"ENTER: save   ESC: cancel", TextRenderer::LIGHT_GRAY};
    if (!st->save_error.empty()) {
        lines[n++] = {st->save_error.c_str(), TextRenderer::BRIGHT_RED};
    }
    drawDialog(st->text, 40, 18, lines, n, TextRenderer::CYAN);

    st->text.endFrame();
}

void drawLoadList(AppState* st) {
    st->text.beginFrame();
    drawFrame(st->text);

    const char* title = " LOAD GAME ";
    st->text.print((80 - (int)std::strlen(title)) / 2, 4, title, TextRenderer::YELLOW);

    if (st->save_list.empty()) {
        const char* msg = "No saves found.";
        st->text.print((80 - (int)std::strlen(msg)) / 2, 18, msg, TextRenderer::LIGHT_GRAY);
    } else {
        int n = (int)st->save_list.size();
        for (int i = 0; i < n && i < 15; i++) {
            int row = 8 + i;
            bool sel = (i == st->save_list_sel);
            uint8_t col = sel ? TextRenderer::BRIGHT_GREEN : TextRenderer::LIGHT_GRAY;
            char line[64];
            std::snprintf(line, sizeof(line), " %s %-20s",
                          sel ? ">>" : "  ", st->save_list[i].c_str());
            st->text.print(20, row, line, col);
        }
    }

    if (!st->save_error.empty()) {
        st->text.print((80 - (int)st->save_error.size()) / 2, 30, st->save_error.c_str(), TextRenderer::BRIGHT_RED);
    }

    const char* foot = "Arrows: select  ENTER: load  ESC: cancel";
    st->text.print((80 - (int)std::strlen(foot)) / 2, 34, foot, TextRenderer::DARK_GRAY);
    st->text.endFrame();
}

bool appendNameChar(std::string& buf, SDL_Keycode key, SDL_Keymod mod, size_t maxlen) {
    if (buf.size() >= maxlen) return false;
    char ch = 0;
    if (key >= SDLK_A && key <= SDLK_Z) {
        ch = (char)('A' + (key - SDLK_A));
        if (!(mod & SDL_KMOD_SHIFT)) ch = (char)(ch - 'A' + 'a');
    } else if (key >= SDLK_0 && key <= SDLK_9) {
        ch = (char)('0' + (key - SDLK_0));
    } else if (key == SDLK_MINUS && (mod & SDL_KMOD_SHIFT)) {
        ch = '_';
    }
    if (ch) { buf.push_back(ch); return true; }
    return false;
}

void restoreFromSave(AppState* st, const SaveData& d) {
    st->hero_name = d.player_name;
    st->level = d.level;
    st->level_spec = makeLevel(d.level);
    st->level_spec.seed_base = d.seed_base;
    st->maze.generate(st->level_spec);
    st->maze.restoreState(d.steps, d.artifacts_mask, d.has_key,
                          d.pos_c, d.pos_r, d.used_help);
    st->timer_on = d.timer_on;
    st->play_ms = d.time_ms;
    st->last_ticks = SDL_GetTicks();
    st->save_error.clear();
    st->state = GameState::PLAYING;
}

// Mode A: every level start gets a unique seed (maze is generated fresh).
// SDL_GetTicks() alone could collide if two starts happen in the same ms;
// we mix in a monotonic counter to guarantee uniqueness.
uint32_t nextSeed() {
    static uint32_t counter = 0;
    Uint64 t = SDL_GetTicks();
    counter++;
    uint32_t s = (uint32_t)(t & 0xFFFFFFFFu) ^ (counter * 2654435761u);
    if (s == 0) s = 1;
    return s;
}

} // namespace

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    (void)argc; (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    auto* state = new AppState{};

    if (!SDL_CreateWindowAndRenderer(kWindowTitle, kWindowWidth, kWindowHeight,
                                     0, &state->window, &state->renderer)) {
        std::fprintf(stderr, "CreateWindowAndRenderer failed: %s\n", SDL_GetError());
        delete state; SDL_Quit();
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderVSync(state->renderer, 1);

    if (!state->text.init(state->renderer, kWindowWidth, kWindowHeight)) {
        std::fprintf(stderr, "TextRenderer init failed: %s\n", SDL_GetError());
    state->text.setStyle(state->style);
        delete state; SDL_Quit();
        return SDL_APP_FAILURE;
    }

    top10Load(state);
    state->last_ticks = SDL_GetTicks();
    state->users.init();
    state->hero_name = state->users.current().name;

    *appstate = state;
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    auto* state = static_cast<AppState*>(appstate);

    if (event->type == SDL_EVENT_QUIT) return SDL_APP_SUCCESS;
    if (event->type != SDL_EVENT_KEY_DOWN) return SDL_APP_CONTINUE;

    SDL_Keycode key = event->key.key;
    SDL_Keymod mod = event->key.mod;

    if (state->show_top10) {
        if (key == SDLK_T || key == SDLK_ESCAPE || key == SDLK_RETURN || key == SDLK_KP_ENTER)
            state->show_top10 = false;
        return SDL_APP_CONTINUE;
    }

    if (state->show_info) {
        if (key == SDLK_I || key == SDLK_ESCAPE) { state->show_info = false; return SDL_APP_CONTINUE; }
        if (key == SDLK_E) { state->lang = 0; return SDL_APP_CONTINUE; }
        if (key == SDLK_R) { state->lang = 1; return SDL_APP_CONTINUE; }
        return SDL_APP_CONTINUE;
    }

    switch (state->state) {
        case GameState::PROFILES:
            if (state->new_user_mode) {
                if (key == SDLK_ESCAPE) { state->new_user_mode = false; state->profile_error.clear(); break; }
                if (key == SDLK_BACKSPACE) { if (!state->new_user_input.empty()) state->new_user_input.pop_back(); break; }
                if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                    if (state->new_user_input.empty()) { state->profile_error = "name required"; break; }
                    if (!state->users.addUser(state->new_user_input)) { state->profile_error = "name exists or invalid"; break; }
                    int ni = (int)state->users.all().size() - 1;
                    state->users.selectUser(ni);
                    state->hero_name = state->users.current().name;
                    state->profile_sel = ni;
                    state->new_user_mode = false;
                    state->profile_error.clear();
                    break;
                }
                appendNameChar(state->new_user_input, key, mod, 10);
                break;
            }
            if (key == SDLK_ESCAPE) { state->state = GameState::TITLE; break; }
            if (key == SDLK_UP) { int n = (int)state->users.all().size(); if (n > 0) state->profile_sel = (state->profile_sel - 1 + n) % n; break; }
            if (key == SDLK_DOWN) { int n = (int)state->users.all().size(); if (n > 0) state->profile_sel = (state->profile_sel + 1) % n; break; }
            if (key == SDLK_N) { state->new_user_input = ""; state->new_user_mode = true; state->profile_error.clear(); break; }
            if (key == SDLK_D) {
                if (state->users.all().size() <= 1) { state->profile_error = "cannot delete the only user"; break; }
                if (state->profile_sel >= 0 && state->profile_sel < (int)state->users.all().size()
                    && state->users.all()[state->profile_sel].name == "Player1") {
                    state->profile_error = "Player1 is protected"; break;
                }
                if (!state->users.deleteUser(state->profile_sel)) { state->profile_error = "delete failed"; break; }
                int n = (int)state->users.all().size();
                if (state->profile_sel >= n) state->profile_sel = n - 1;
                state->hero_name = state->users.current().name;
                state->profile_error.clear();
                break;
            }
            if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                if (state->profile_sel >= 0 && state->profile_sel < (int)state->users.all().size()) {
                    state->users.selectUser(state->profile_sel);
                    state->hero_name = state->users.current().name;
                    state->state = GameState::TITLE;
                }
                break;
            }
            break;

        case GameState::TITLE:
            if (key == SDLK_ESCAPE || key == SDLK_Q) return SDL_APP_SUCCESS;
            if (key == SDLK_T) { state->timer_on = !state->timer_on; break; }
            if (key == SDLK_F) { state->style = (state->style + 1) % 3; state->text.setStyle(state->style); break; }
            if (key == SDLK_U) {
                state->profile_sel = state->users.currentIndex();
                state->new_user_mode = false;
                state->profile_error.clear();
                state->state = GameState::PROFILES;
                break;
            }
            if (key == SDLK_L) {
                state->save_list = listSaves();
                state->save_list_sel = 0;
                state->save_error.clear();
                state->state = GameState::LOAD_LIST;
                break;
            }
            if (key == SDLK_M) {
                state->map_cursor_level = state->selected_level;
                state->state = GameState::LEVEL_MAP;
                break;
            }
            if (key == SDLK_UP) {
                state->selected_level--;
                if (state->selected_level < 1) state->selected_level = kMaxSelectableLevel;
                break;
            }
            if (key == SDLK_DOWN) {
                state->selected_level++;
                if (state->selected_level > kMaxSelectableLevel) state->selected_level = 1;
                break;
            }
            if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                if (state->hero_name.empty()) state->hero_name = "Player1";
                state->level = state->selected_level;
                state->level_spec = makeLevel(state->level);
                state->level_spec.seed_base = nextSeed();
                state->maze.generate(state->level_spec);
                state->play_ms = 0;
                state->last_ticks = SDL_GetTicks();
                state->state = GameState::INTRO;
                break;
            }
                        break;

        case GameState::INTRO:
            if (key == SDLK_ESCAPE) { state->state = GameState::TITLE; break; }
            if (key == SDLK_SPACE) {
                if (state->level_spec.stub) break;
                state->play_ms = 0;
                state->last_ticks = SDL_GetTicks();
                state->state = GameState::PLAYING;
            }
            break;

        case GameState::LEVEL_MAP:
            if (key == SDLK_ESCAPE || key == SDLK_M) { state->state = GameState::TITLE; break; }
            if (key == SDLK_LEFT) {
                int col = state->map_cursor_level % 10;
                col = (col + 9) % 10;
                state->map_cursor_level = (state->map_cursor_level / 10) * 10 + col;
                break;
            }
            if (key == SDLK_RIGHT) {
                int col = state->map_cursor_level % 10;
                col = (col + 1) % 10;
                state->map_cursor_level = (state->map_cursor_level / 10) * 10 + col;
                break;
            }
            if (key == SDLK_UP) {
                int row = state->map_cursor_level / 10;
                row = (row + 9) % 10;
                state->map_cursor_level = row * 10 + (state->map_cursor_level % 10);
                break;
            }
            if (key == SDLK_DOWN) {
                int row = state->map_cursor_level / 10;
                row = (row + 1) % 10;
                state->map_cursor_level = row * 10 + (state->map_cursor_level % 10);
                break;
            }
            if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                int lv = state->map_cursor_level;
                if (lv >= 1 && lv <= kMaxSelectableLevel) {
                    state->selected_level = lv;
                    state->state = GameState::TITLE;
                }
                break;
            }
            break;

        case GameState::PLAYING:
            if (key == SDLK_ESCAPE) { state->state = GameState::TITLE; break; }
            if (key == SDLK_P) { state->state = GameState::PAUSED; break; }
            if (key == SDLK_T) { state->show_top10 = true; break; }
            if (key == SDLK_H) { state->maze.toggleHint(); break; }
            if (key == SDLK_Q) {
                state->state_before_dialog = GameState::PLAYING;
                state->state = GameState::QUIT_CONFIRM;
                break;
            }
            if (key == SDLK_S) {
                state->save_input = state->hero_name;
                state->save_error.clear();
                state->save_and_quit = false;
                state->state = GameState::SAVE_NAME;
                break;
            }
            if (key == SDLK_R) {
                state->level_spec.seed_base = nextSeed();
                state->maze.generate(state->level_spec);
                state->play_ms = 0;
                state->last_ticks = SDL_GetTicks();
                break;
            }
            switch (key) {
                case SDLK_UP:    state->maze.tryMove( 0, -1); break;
                case SDLK_DOWN:  state->maze.tryMove( 0,  1); break;
                case SDLK_LEFT:  state->maze.tryMove(-1,  0); break;
                case SDLK_RIGHT: state->maze.tryMove( 1,  0); break;
                default: break;
            }
            if (state->maze.isLevelComplete()) {
                state->state = GameState::LEVEL_COMPLETE;
                    state->users.markCompleted(state->level);
                    state->users.save();
                Record rec;
                rec.rating = state->maze.rating();
                rec.level = state->level;
                rec.time_sec = state->timer_on ? (int)(state->play_ms / 1000) : -1;
                rec.steps = state->maze.steps();
                rec.name = state->hero_name;
                top10Add(state, rec);
            }
            break;

        case GameState::PAUSED:
            if (key == SDLK_P) { state->state = GameState::PLAYING; break; }
            if (key == SDLK_ESCAPE) { state->state = GameState::TITLE; break; }
            if (key == SDLK_Q) {
                state->state_before_dialog = GameState::PAUSED;
                state->state = GameState::QUIT_CONFIRM;
                break;
            }
            if (key == SDLK_S) {
                state->save_input = state->hero_name;
                state->save_error.clear();
                state->save_and_quit = false;
                state->state = GameState::SAVE_NAME;
                break;
            }
            if (key == SDLK_R) {
                state->level_spec.seed_base = nextSeed();
                state->maze.generate(state->level_spec);
                state->play_ms = 0;
                state->last_ticks = SDL_GetTicks();
                state->state = GameState::PLAYING;
                break;
            }
            break;

        case GameState::LEVEL_COMPLETE:
            if (key == SDLK_ESCAPE || key == SDLK_Q) { state->state = GameState::TITLE; break; }
            if (key == SDLK_T) { state->show_top10 = true; break; }
            if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                state->level++;
                state->level_spec = makeLevel(state->level);
                state->level_spec.seed_base = nextSeed();
                state->maze.generate(state->level_spec);
                state->play_ms = 0;
                state->last_ticks = SDL_GetTicks();
                state->state = GameState::INTRO;
            }
            break;

        case GameState::QUIT_CONFIRM:
            if (key == SDLK_ESCAPE) {
                state->state = state->state_before_dialog;
                break;
            }
            if (key == SDLK_Q) return SDL_APP_SUCCESS;
            if (key == SDLK_S) {
                state->save_input = state->hero_name;
                state->save_error.clear();
                state->save_and_quit = true;
                state->state = GameState::SAVE_NAME;
                break;
            }
            break;
        case GameState::SAVE_NAME:
            if (key == SDLK_ESCAPE) {
                state->save_error.clear();
                state->state = state->save_and_quit ? GameState::QUIT_CONFIRM
                                                    : state->state_before_dialog;
                break;
            }
            if (key == SDLK_BACKSPACE) {
                if (!state->save_input.empty()) state->save_input.pop_back();
                break;
            }
            if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                if (state->save_input.empty()) { state->save_error = "name required"; break; }
                SaveData d;
                d.player_name = state->hero_name;
                d.level = state->level;
                d.seed_base = state->level_spec.seed_base;
                d.timer_on = state->timer_on;
                d.time_ms = state->play_ms;
                d.steps = state->maze.steps();
                d.artifacts_mask = state->maze.artifactMask();
                d.has_key = state->maze.hasKey();
                d.pos_c = state->maze.playerCol();
                d.pos_r = state->maze.playerRow();
                d.used_help = state->maze.usedHelp();
                std::string err;
                if (!saveGame(d, state->save_input, err)) {
                    state->save_error = err;
                    break;
                }
                state->save_error.clear();
                if (state->save_and_quit) return SDL_APP_SUCCESS;
                state->state = GameState::PLAYING;
                break;
            }
            appendNameChar(state->save_input, key, mod, 10);
            break;

        case GameState::LOAD_LIST:
            if (key == SDLK_ESCAPE) { state->save_error.clear(); state->state = GameState::TITLE; break; }
            if (state->save_list.empty()) break;
            if (key == SDLK_UP) {
                state->save_list_sel = (state->save_list_sel - 1 + (int)state->save_list.size()) % (int)state->save_list.size();
                break;
            }
            if (key == SDLK_DOWN) {
                state->save_list_sel = (state->save_list_sel + 1) % (int)state->save_list.size();
                break;
            }
            if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
                SaveData d;
                std::string err;
                if (!loadGame(d, state->save_list[state->save_list_sel], err)) {
                    state->save_error = err;
                    break;
                }
                restoreFromSave(state, d);
                break;
            }
            break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    auto* state = static_cast<AppState*>(appstate);

    Uint64 now = SDL_GetTicks();
    if (state->last_ticks != 0) {
        Uint64 dt = now - state->last_ticks;
        if (state->state == GameState::PLAYING && !state->show_top10 && state->timer_on)
            state->play_ms += dt;
    }
    state->last_ticks = now;

    switch (state->state) {
        case GameState::TITLE:          drawTitle(state); break;
        case GameState::PROFILES:       drawProfiles(state); break;
        case GameState::LEVEL_MAP:      drawLevelMap(state); break;
        case GameState::INTRO:          drawIntro(state); break;
        case GameState::PLAYING:        drawPlaying(state); break;
        case GameState::PAUSED:         drawPaused(state); break;
        case GameState::LEVEL_COMPLETE: drawComplete(state); break;
        case GameState::QUIT_CONFIRM:   drawQuitConfirm(state); break;
        case GameState::SAVE_NAME:      drawSaveName(state); break;
        case GameState::LOAD_LIST:      drawLoadList(state); break;
    }

    SDL_RenderPresent(state->renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    (void)result;
    auto* state = static_cast<AppState*>(appstate);
    if (!state) return;

    state->text.shutdown();
    if (state->renderer) SDL_DestroyRenderer(state->renderer);
    if (state->window)   SDL_DestroyWindow(state->window);
    delete state;
    SDL_Quit();
}
