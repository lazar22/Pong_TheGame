//
// Created by Lazar on 10/26/2025.
//

#ifndef RENDERER_STATE_H
#define RENDERER_STATE_H

#include <windows.h>

struct RANDER_STATE
{
    int width;
    int height;
    void* memory;
    BITMAPINFO bitmapInfo;
};

#endif //RENDERER_STATE_H
