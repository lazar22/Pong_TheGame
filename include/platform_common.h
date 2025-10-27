//
// Created by Lazar on 10/26/2025.
//

#ifndef PLATFORM_COMMON_H
#define PLATFORM_COMMON_H

namespace platform_common
{
    struct BUTTON_STATE
    {
        bool is_down;
        bool changed;
    };

    enum
    {
        BUTTON_UP,
        BUTTON_DOWN,
        BUTTON_W,
        BUTTON_S,

        BUTTON_LEFT,
        BUTTON_RIGHT,

        BUTTON_ENTER,

        BUTTON_COUNT
    };

    struct INPUT
    {
        BUTTON_STATE buttons[BUTTON_COUNT];
    };
}

#endif //PLATFORM_COMMON_H
