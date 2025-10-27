//
// Created by Lazar on 10/26/2025.
//

#include "renderer.h"

static constexpr float PRECISION = {0.01f};

const char* letters[][7] = {
    " 00",
    "0  0",
    "0  0",
    "0000",
    "0  0",
    "0  0",
    "0  0",

    "000",
    "0  0",
    "0  0",
    "000",
    "0  0",
    "0  0",
    "000",

    " 000",
    "0",
    "0",
    "0",
    "0",
    "0",
    " 000",

    "000",
    "0  0",
    "0  0",
    "0  0",
    "0  0",
    "0  0",
    "000",

    "0000",
    "0",
    "0",
    "000",
    "0",
    "0",
    "0000",

    "0000",
    "0",
    "0",
    "000",
    "0",
    "0",
    "0",

    " 000",
    "0",
    "0",
    "0 00",
    "0  0",
    "0  0",
    " 000",

    "0  0",
    "0  0",
    "0  0",
    "0000",
    "0  0",
    "0  0",
    "0  0",

    "000",
    " 0",
    " 0",
    " 0",
    " 0",
    " 0",
    "000",

    " 000",
    "   0",
    "   0",
    "   0",
    "0  0",
    "0  0",
    " 000",

    "0  0",
    "0  0",
    "0 0",
    "00",
    "0 0",
    "0  0",
    "0  0",

    "0",
    "0",
    "0",
    "0",
    "0",
    "0",
    "0000",

    "00 00",
    "0 0 0",
    "0 0 0",
    "0   0",
    "0   0",
    "0   0",
    "0   0",

    "00  0",
    "0 0 0",
    "0 0 0",
    "0 0 0",
    "0 0 0",
    "0 0 0",
    "0  00",

    "0000",
    "0  0",
    "0  0",
    "0  0",
    "0  0",
    "0  0",
    "0000",

    " 000",
    "0  0",
    "0  0",
    "000",
    "0",
    "0",
    "0",

    " 000 ",
    "0   0",
    "0   0",
    "0   0",
    "0 0 0",
    "0  0 ",
    " 00 0",

    "000",
    "0  0",
    "0  0",
    "000",
    "0  0",
    "0  0",
    "0  0",

    " 000",
    "0",
    "0 ",
    " 00",
    "   0",
    "   0",
    "000 ",

    "000",
    " 0",
    " 0",
    " 0",
    " 0",
    " 0",
    " 0",

    "0  0",
    "0  0",
    "0  0",
    "0  0",
    "0  0",
    "0  0",
    " 00",

    "0   0",
    "0   0",
    "0   0",
    "0   0",
    "0   0",
    " 0 0",
    "  0",

    "0   0 ",
    "0   0",
    "0   0",
    "0 0 0",
    "0 0 0",
    "0 0 0",
    " 0 0 ",

    "0   0",
    "0   0",
    " 0 0",
    "  0",
    " 0 0",
    "0   0",
    "0   0",

    "0   0",
    "0   0",
    " 0 0",
    "  0",
    "  0",
    "  0",
    "  0",

    "0000",
    "   0",
    "  0",
    " 0",
    "0",
    "0",
    "0000",

    "",
    "",
    "",
    "",
    "",
    "",
    "0",

    "   0",
    "  0",
    "  0",
    " 0",
    " 0",
    "0",
    "0",
};

void renderer::render_frame(const HDC& _device_context)
{
    StretchDIBits(_device_context, 0, 0, render_state_t.width, render_state_t.height,
                  0, 0, render_state_t.width, render_state_t.height,
                  render_state_t.memory, &render_state_t.bitmapInfo, DIB_RGB_COLORS, SRCCOPY);
    device_context = _device_context;
}

void renderer::clear_screen(const unsigned int& color) const
{
    unsigned int* pixel = (unsigned int*)render_state_t.memory;
    for (int y = 0; y < render_state_t.height; y++)
    {
        for (int x = 0; x < render_state_t.width; x++)
        {
            *pixel++ = color;
        }
    }
}

void renderer::draw_rectangle(const RECTANGLE& rectangle_t,
                              const unsigned int& color) const
{
    const RECTANGLE rect = {
        .x = clamp(0, rectangle_t.x, render_state_t.width),
        .y = clamp(0, rectangle_t.y, render_state_t.height),
        .width = clamp(0, (rectangle_t.x + rectangle_t.width), render_state_t.width),
        .height = clamp(0, (rectangle_t.y + rectangle_t.height), render_state_t.height)
    };

    for (int y = rect.y; y < rect.height; y++)
    {
        unsigned int* pixel = (unsigned int*)render_state_t.memory + rect.x + y * render_state_t.width;
        for (int x = rect.x; x < rect.width; x++)
        {
            *pixel++ = color;
        }
    }
}

void renderer::draw_fixed_rectangle(const FIXED_RECTANGLE& rectangle_t, const unsigned int& color) const
{
    const auto render_height = static_cast<float>(render_state_t.height);
    const auto render_width = static_cast<float>(render_state_t.width);

    float rect_x = rectangle_t.x * render_height * PRECISION;
    float rect_y = rectangle_t.y * render_height * PRECISION;

    const float rect_half_width = rectangle_t.width * render_height * PRECISION;
    const float rect_half_height = rectangle_t.height * render_height * PRECISION;

    rect_x += render_width / 2.0f;
    rect_y += render_height / 2.0f;

    const RECTANGLE rect = {
        .x = static_cast<int>(rect_x - rect_half_width),
        .y = static_cast<int>(rect_y - rect_half_height),
        .width = static_cast<int>(rect_half_width * 2.0f),
        .height = static_cast<int>(rect_half_height * 2.0f)
    };

    draw_rectangle(rect, color);
}

void renderer::draw_text_number(const int& score, const float& position_x, const float& position_y,
                                const float& txt_size, const unsigned int& color) const
{
    constexpr float thickness = 0.25f;
    constexpr float middle_offset = 0.1f;

    const float half_size = txt_size * 0.5f;
    const float horizontal_offset = txt_size * 2.0f + half_size;

    const FIXED_RECTANGLE upper_horizontal = {
        position_x + middle_offset,
        position_y + horizontal_offset,
        txt_size,
        half_size * thickness
    };

    const FIXED_RECTANGLE lower_horizontal = {
        position_x + middle_offset,
        position_y - horizontal_offset + half_size - thickness,
        txt_size,
        half_size * thickness
    };

    const FIXED_RECTANGLE upper_left_vertical = {
        position_x - txt_size,
        position_y + txt_size + thickness,
        half_size * thickness,
        txt_size
    };

    const FIXED_RECTANGLE lower_left_vertical = {
        position_x - txt_size, position_y - txt_size,
        half_size * thickness,
        txt_size
    };

    const FIXED_RECTANGLE upper_right_vertical = {
        position_x + txt_size + thickness,
        position_y + txt_size + thickness,
        half_size * thickness,
        txt_size
    };

    const FIXED_RECTANGLE lower_right_vertical = {
        position_x + txt_size + thickness,
        position_y - txt_size,
        half_size * thickness,
        txt_size
    };

    const FIXED_RECTANGLE middle_vertical = {
        position_x + middle_offset,
        position_y + half_size - thickness - middle_offset,
        txt_size,
        half_size * thickness
    };

    switch (score)
    {
    case 0:
        {
            const FIXED_RECTANGLE zero[6] = {
                upper_horizontal, lower_horizontal, upper_right_vertical, lower_right_vertical,
                upper_left_vertical, lower_left_vertical
            };
            digital_number(zero, 6, &color);
        }
        break;
    case 1:
        {
            const FIXED_RECTANGLE one[2] = {
                upper_right_vertical, lower_right_vertical
            };
            digital_number(one, 2, &color);
        }
        break;
    case 2:
        {
            const FIXED_RECTANGLE two[5] = {
                upper_horizontal, lower_horizontal, upper_right_vertical, middle_vertical,
                lower_left_vertical
            };
            digital_number(two, 5, &color);
        }
        break;
    case 3:
        {
            const FIXED_RECTANGLE three[5] = {
                upper_horizontal, lower_horizontal, upper_right_vertical, middle_vertical,
                lower_right_vertical
            };
            digital_number(three, 5, &color);
        }
        break;
    case 4:
        {
            const FIXED_RECTANGLE four[4] = {
                upper_right_vertical, lower_right_vertical,
                upper_left_vertical, middle_vertical
            };
            digital_number(four, 4, &color);
        }
        break;
    case 5:
        {
            const FIXED_RECTANGLE five[5] = {
                upper_horizontal, lower_horizontal, upper_left_vertical, middle_vertical,
                lower_right_vertical
            };
            digital_number(five, 5, &color);
        }
        break;
    case 6:
        {
            const FIXED_RECTANGLE six[5] = {
                lower_right_vertical, upper_left_vertical, lower_left_vertical,
                lower_horizontal, middle_vertical
            };
            digital_number(six, 5, &color);
        }
        break;
    case 7:
        {
            const FIXED_RECTANGLE seven[3] = {
                upper_horizontal, lower_right_vertical,
                upper_right_vertical
            };
            digital_number(seven, 3, &color);
        }
        break;
    case 8:
        {
            const FIXED_RECTANGLE eight[7] = {
                upper_horizontal, lower_horizontal,
                upper_right_vertical, lower_right_vertical,
                upper_left_vertical, lower_left_vertical,
                middle_vertical
            };
            digital_number(eight, 7, &color);
        }
        break;
    case 9:
        {
            const FIXED_RECTANGLE nine[5] = {
                upper_horizontal, upper_right_vertical, lower_right_vertical,
                upper_left_vertical, middle_vertical,
            };
            digital_number(nine, 5, &color);
        }
        break;
    }
}

void renderer::draw_digital_text(const char* text, float position_x, float position_y,
                                 const float& txt_size, const unsigned int& color) const
{
    const float half_size = txt_size * 0.5f;
    const float original_y = position_y;

    while (*text)
    {
        if (*text != 32)
        {
            const char** letter_a = letters[*text - 'A'];
            const float original_x = position_x;

            for (int i = 0; i < 7; i++)
            {
                const char* row = letter_a[i];
                while (*row)
                {
                    if (*row == '0')
                    {
                        draw_fixed_rectangle({position_x, position_y, half_size, half_size}, color);
                    }
                    position_x += txt_size;
                    row++;
                }

                position_y -= txt_size;
                position_x = original_x;
            }
        }

        position_x += txt_size * 6.0f;
        position_y = original_y;

        text++;
    }
}


inline void renderer::digital_number(const FIXED_RECTANGLE* rect, const int& rect_len, const unsigned* color) const
{
    if (rect)
    {
        for (int i = 0; i < rect_len; i++)
        {
            draw_fixed_rectangle(rect[i], *color);
        }
    }
}

inline int renderer::clamp(const int& min, const int& value, const int& max)
{
    int result{0};

    if (value < min)
    {
        result = min;
    }
    else if (value > max)
    {
        result = max;
    }
    else
    {
        result = value;
    }

    return result;
}

