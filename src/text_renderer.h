#pragma once
#include <SDL3/SDL.h>
#include <cstdint>

class TextRenderer {
public:
    static constexpr int COLS = 80;
    static constexpr int ROWS = 40;

    enum Color : uint8_t {
        BLACK = 0, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHT_GRAY,
        DARK_GRAY, BRIGHT_BLUE, BRIGHT_GREEN, BRIGHT_CYAN,
        BRIGHT_RED, BRIGHT_MAGENTA, YELLOW, WHITE
    };

    bool init(SDL_Renderer* renderer, int window_w, int window_h);
    void shutdown();
    void beginFrame();
    void putChar(int col, int row, char ch, uint8_t color);
    void putBox(int col, int row, uint8_t mask, uint8_t color);
    void fillCell(int col, int row, uint8_t color);
    void print(int col, int row, const char* str, uint8_t color);
    void endFrame();

    static SDL_Color vgaColor(uint8_t index);

private:
    SDL_Renderer* renderer_ = nullptr;
    SDL_Texture*  atlas_    = nullptr;
    int window_w_ = 0;
    int window_h_ = 0;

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
    constexpr int ATLAS_W = 128;
    constexpr int ATLAS_H = 128;

    atlas_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGBA8888,
                               SDL_TEXTUREACCESS_TARGET, ATLAS_W, ATLAS_H);
    if (!atlas_) return false;

    SDL_Texture* prev_target = SDL_GetRenderTarget(renderer_);
    if (!SDL_SetRenderTarget(renderer_, atlas_)) {
        SDL_DestroyTexture(atlas_);
        atlas_ = nullptr;
        return false;
    }

    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 0);
    SDL_RenderClear(renderer_);

    SDL_SetRenderScale(renderer_, 1.0f, 2.0f);
    SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    for (int i = 0; i < 95; i++) {
        char ch = (char)(32 + i);
        int col = i % 16;
        int row = i / 16;
        char buf[2] = {ch, '\0'};
        SDL_RenderDebugText(renderer_, (float)(col * 8), (float)(row * 8), buf);
    }

    SDL_SetRenderScale(renderer_, 1.0f, 1.0f);
    SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);

    for (int mask = 0; mask < 16; mask++) {
        int slot = 95 + mask;
        int s_col = slot % 16;
        int s_row = slot / 16;
        int px = s_col * 8;
        int py = s_row * 16;

        auto fill = [&](int x, int y, int w, int h) {
            SDL_FRect r{(float)(px + x), (float)(py + y), (float)w, (float)h};
            SDL_RenderFillRect(renderer_, &r);
        };

        if (mask & 1) fill(3, 0, 2, 9);
        if (mask & 2) fill(3, 7, 2, 9);
        if (mask & 4) fill(3, 7, 5, 2);
        if (mask & 8) fill(0, 7, 5, 2);
    }

    SDL_SetRenderTarget(renderer_, prev_target);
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
    if (slot < 0 || slot >= 128) return;

    int src_col = slot % 16;
    int src_row = slot / 16;

    SDL_FRect srcRect{(float)(src_col * 8), (float)(src_row * 16), 8.0f, 16.0f};
    SDL_FRect dstRect{(float)(col * 8),     (float)(row * 16),     8.0f, 16.0f};

    SDL_Color c = vgaColor(color);
    SDL_SetTextureColorMod(atlas_, c.r, c.g, c.b);
    SDL_RenderTexture(renderer_, atlas_, &srcRect, &dstRect);
}

inline void TextRenderer::putChar(int col, int row, char ch, uint8_t color) {
    if (ch < 32 || ch >= 127) return;
    putSlot(col, row, (int)ch - 32, color);
}

inline void TextRenderer::putBox(int col, int row, uint8_t mask, uint8_t color) {
    putSlot(col, row, 95 + (mask & 0x0F), color);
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

inline void TextRenderer::endFrame() {
    SDL_SetRenderViewport(renderer_, nullptr);
}
