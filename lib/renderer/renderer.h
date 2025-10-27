//
// Created by Lazar on 10/26/2025.
//

#ifndef RENDERER_H
#define RENDERER_H

#include "renderer_state.h"

#define BG_COLOR 0xB8AEAD

struct RECTANGLE
{
    int x;
    int y;
    int width;
    int height;
};

struct FIXED_RECTANGLE
{
    float x;
    float y;
    float width;
    float height;
};

class renderer
{
    RANDER_STATE render_state_t;
    HDC device_context;

public:
    explicit renderer(const RANDER_STATE& _render_state_t) : render_state_t{_render_state_t}
    {
    };

    ~renderer() = default;

public:
    void render_frame(const HDC& _device_context);

    void clear_screen(const unsigned int& color) const;

    void draw_rectangle(const RECTANGLE& rectangle_t, const unsigned int& color) const;

    void draw_fixed_rectangle(const FIXED_RECTANGLE& rectangle_t, const unsigned int& color) const;

    void draw_text_number(const int& score, const float& position_x, const float& position_y,
                          const float& txt_size, const unsigned int& color) const;

    void draw_digital_text(const char* text, float position_x, float position_y,
                           const float& txt_size, const unsigned int& color) const;

private:
    static inline int clamp(const int& min, const int& value, const int& max);

    inline void digital_number(const FIXED_RECTANGLE* rect, const int& rect_len, const unsigned* color) const;
};

#endif //RENDERER_H
