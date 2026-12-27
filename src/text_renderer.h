#pragma once
#include <SDL3/SDL.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "fonts/terminus_8x16_cp437.h"
#include "fonts/terminus_8x16_cp866.h"
#include "utf8_conv.h"
#include "fonts/petscii_8x16.h"

class TextRenderer {
public:
    static constexpr int COLS = 80;
    static constexpr int ROWS = 40;

    static constexpr int ATLAS_COLS = 32;
    static constexpr int ATLAS_ROWS = 32;
    static constexpr int ATLAS_W = ATLAS_COLS * 8;
    static constexpr int ATLAS_H = ATLAS_ROWS * 16;

    // slot layout: 0..255 CP437, 256..511 CP866, 512..527 boxes (mask 0..15)
    static constexpr int SLOT_BOX = 512;
    static constexpr int SLOT_PETSCII = 528;

    enum Color : uint8_t {
        BLACK = 0, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHT_GRAY,
        DARK_GRAY, BRIGHT_BLUE, BRIGHT_GREEN, BRIGHT_CYAN,
        BRIGHT_RED, BRIGHT_MAGENTA, YELLOW, WHITE
    };

    bool init(SDL_Renderer* renderer, int window_w, int window_h);
    void shutdown();
    void beginFrame();
    void putCharCP(int col, int row, uint16_t code, uint8_t color);
    void putChar(int col, int row, char ch, uint8_t color);
    void setStyle(int s) { style_ = s; }
    int getStyle() const { return style_; }
    void putBox(int col, int row, uint8_t mask, uint8_t color);
    void fillCell(int col, int row, uint8_t color);
    void print(int col, int row, const char* str, uint8_t color);
    void printCp866(int col, int row, const char* utf8, uint8_t color);
    void printPetscii(int col, int row, const char* utf8, uint8_t color);
    void endFrame();

    static SDL_Color vgaColor(uint8_t index);

private:
    SDL_Renderer* renderer_ = nullptr;
    SDL_Texture*  atlas_    = nullptr;
    int window_w_ = 0;
    int window_h_ = 0;
    int style_ = 0;

    bool buildAtlas();
    void putSlot(int col, int row, int slot, uint8_t color);
};

inline bool TextRenderer::init(SDL_Renderer* renderer, int window_w, int window_h) {
    renderer_ = renderer;
    window_w_ = window_w;
    window_h_ = window_h;
    return buildAtlas();
}

inline void TextRenderer::shutdown() {
    if (atlas_) { SDL_DestroyTexture(atlas_); atlas_ = nullptr; }
}

inline SDL_Color TextRenderer::vgaColor(uint8_t index) {
    static const SDL_Color palette[16] = {
        {  0,   0,   0, 255}, {  0,   0, 170, 255}, {  0, 170,   0, 255}, {  0, 170, 170, 255},
        {170,   0,   0, 255}, {170,   0, 170, 255}, {170,  85,   0, 255}, {170, 170, 170, 255},
        { 85,  85,  85, 255}, { 85,  85, 255, 255}, { 85, 255,  85, 255}, { 85, 255, 255, 255},
        {255,  85,  85, 255}, {255,  85, 255, 255}, {255, 255,  85, 255}, {255, 255, 255, 255},
    };
    return palette[index & 0x0F];
}

inline bool TextRenderer::buildAtlas() {
    atlas_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA8888,
                               SDL_TEXTUREACCESS_STATIC, ATLAS_W, ATLAS_H);
    if (!atlas_) return false;

    std::vector<uint32_t> pixels(ATLAS_W * ATLAS_H, 0);

    auto plot = [&](int x, int y) {
        if (x < 0 || x >= ATLAS_W || y < 0 || y >= ATLAS_H) return;
        pixels[y * ATLAS_W + x] = 0xFFFFFFFFu;
    };

    auto drawGlyph = [&](int slot, const uint8_t* glyph) {
        int sc = slot % ATLAS_COLS;
        int sr = slot / ATLAS_COLS;
        for (int row = 0; row < 16; row++) {
            uint8_t bits = glyph[row];
            for (int px = 0; px < 8; px++)
                if (bits & (0x80 >> px)) plot(sc * 8 + px, sr * 16 + row);
        }
    };

    for (int i = 0; i < 256; i++) drawGlyph(i, terminus_cp437[i]);
    for (int i = 0; i < 256; i++) drawGlyph(256 + i, terminus_cp866[i]);

    for (int mask = 0; mask < 16; mask++) {
        int slot = SLOT_BOX + mask;
        int sc = slot % ATLAS_COLS;
        int sr = slot / ATLAS_COLS;
        auto fill = [&](int x, int y, int w, int h) {
            for (int yy = y; yy < y + h; yy++)
                for (int xx = x; xx < x + w; xx++)
                    plot(sc * 8 + xx, sr * 16 + yy);
        };
        if (mask & 1) fill(3, 0, 2, 9);
        if (mask & 2) fill(3, 7, 2, 9);
        if (mask & 4) fill(3, 7, 5, 2);
        if (mask & 8) fill(0, 7, 5, 2);
    }

    for (int i = 0; i < 256; i++) drawGlyph(SLOT_PETSCII + i, petscii_8x16[i]);

    SDL_UpdateTexture(atlas_, NULL, pixels.data(), ATLAS_W * 4);
    SDL_SetTextureBlendMode(atlas_, SDL_BLENDMODE_BLEND);
    return true;
}

inline void TextRenderer::beginFrame() {
    SDL_SetRenderViewport(renderer_, nullptr);
    SDL_SetRenderScale(renderer_, 1.0f, 1.0f);
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
    SDL_RenderClear(renderer_);

    const int area_w = COLS * 8;
    const int area_h = ROWS * 16;
    SDL_Rect vp{
        (window_w_ - area_w) / 2,
        (window_h_ - area_h) / 2,
        area_w, area_h
    };
    SDL_SetRenderViewport(renderer_, &vp);
}

inline void TextRenderer::putSlot(int col, int row, int slot, uint8_t color) {
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS) return;
    if (!atlas_) return;
    if (slot < 0 || slot >= 1024) return;

    int sc = slot % ATLAS_COLS;
    int sr = slot / ATLAS_COLS;

    SDL_FRect srcRect{(float)(sc * 8), (float)(sr * 16), 8.0f, 16.0f};
    SDL_FRect dstRect{(float)(col * 8), (float)(row * 16), 8.0f, 16.0f};

    SDL_Color c = vgaColor(color);
    SDL_SetTextureColorMod(atlas_, c.r, c.g, c.b);
    SDL_RenderTexture(renderer_, atlas_, &srcRect, &dstRect);
}

inline void TextRenderer::putCharCP(int col, int row, uint16_t code, uint8_t color) {
    if (code < 0x100) putSlot(col, row, (int)code, color);
    else if (code < 0x200) putSlot(col, row, 256 + (code - 0x100), color);
    else if (code >= 0x300 && code < 0x400) putSlot(col, row, SLOT_PETSCII + (code & 0xFF), color);
    else putSlot(col, row, 0x3F, color);
}

inline void TextRenderer::putChar(int col, int row, char ch, uint8_t color) {
    uint8_t code = (uint8_t)ch;
    if (style_ == 2 && code < 128) {
        uint8_t pc = ASCII_TO_PETSCII[code];
        putSlot(col, row, SLOT_PETSCII + pc, color);
    } else if (style_ == 1) {
        putSlot(col, row, 256 + code, color);
    } else {
        putSlot(col, row, (int)code, color);
    }
}

inline void TextRenderer::putBox(int col, int row, uint8_t mask, uint8_t color) {
    putSlot(col, row, SLOT_BOX + (mask & 0x0F), color);
}

inline void TextRenderer::fillCell(int col, int row, uint8_t color) {
    if (col < 0 || col >= COLS || row < 0 || row >= ROWS) return;
    if (!renderer_) return;
    SDL_Color c = vgaColor(color);
    SDL_SetRenderDrawColor(renderer_, c.r, c.g, c.b, 255);
    SDL_FRect r{(float)(col * 8), (float)(row * 16), 8.0f, 16.0f};
    SDL_RenderFillRect(renderer_, &r);
}

inline void TextRenderer::print(int col, int row, const char* str, uint8_t color) {
    if (!str) return;
    for (int i = 0; str[i] != '\0'; i++) putChar(col + i, row, str[i], color);
}

inline void TextRenderer::printCp866(int col, int row, const char* utf8, uint8_t color) {
    if (!utf8) return;
    std::string cp = utf8ToCp866(utf8);
    for (size_t i = 0; i < cp.size(); i++)
        putCharCP(col + (int)i, row, (uint16_t)(0x100 + (uint8_t)cp[i]), color);
}

inline void TextRenderer::printPetscii(int col, int row, const char* utf8, uint8_t color) {
    if (!utf8) return;
    std::string cp = utf8ToPetscii(utf8);
    for (size_t i = 0; i < cp.size(); i++)
        putCharCP(col + (int)i, row, (uint16_t)(0x300 + (uint8_t)cp[i]), color);
}

inline void TextRenderer::endFrame() {
    SDL_SetRenderViewport(renderer_, nullptr);
}
