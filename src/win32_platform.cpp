#include <algorithm>
#include <windows.h>

#include "platform_common.h"
#include "renderer_state.h"
#include "renderer.h"
#include "game.h"

RANDER_STATE render_state_t;

static bool running{true};

LRESULT CALLBACK window_call(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result{0};

    switch (uMsg)
    {
    case WM_CLOSE:
    case WM_DESTROY:
        {
            running = false;
        }
        break;

    case WM_SIZE:
        {
            RECT rect{};
            GetClientRect(hwnd, &rect);

            render_state_t.width = rect.right - rect.left;
            render_state_t.height = rect.bottom - rect.top;

            const int buffer_size = render_state_t.width * render_state_t.height * sizeof(unsigned int);

            if (render_state_t.memory)
            {
                VirtualFree(render_state_t.memory, 0, MEM_RELEASE);
            }

            render_state_t.memory = VirtualAlloc(nullptr, buffer_size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

            render_state_t.bitmapInfo.bmiHeader.biSize = sizeof(render_state_t.bitmapInfo.bmiHeader);
            render_state_t.bitmapInfo.bmiHeader.biWidth = render_state_t.width;
            render_state_t.bitmapInfo.bmiHeader.biHeight = render_state_t.height;
            render_state_t.bitmapInfo.bmiHeader.biPlanes = 1;
            render_state_t.bitmapInfo.bmiHeader.biBitCount = 32;
            render_state_t.bitmapInfo.bmiHeader.biCompression = BI_RGB;
        }
        break;
    default:
        result = DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    return result;
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    WNDCLASSEXA wc = {};
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = window_call;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "Game";

    RegisterClassExA(&wc);

    const HWND window = CreateWindowA(wc.lpszClassName, "My First Game",
                                      WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
                                      1280, 720, nullptr, nullptr, hInstance, nullptr);
    const HDC device_context = GetDC(window);

    platform_common::INPUT input = {};

    static float delta_time{0};
    LARGE_INTEGER frame_begin_time{};
    QueryPerformanceCounter(&frame_begin_time);

    float performance_frequency;
    {
        LARGE_INTEGER perf;
        QueryPerformanceFrequency(&perf);
        performance_frequency = static_cast<float>(perf.QuadPart);
    };

    while (running)
    {
        MSG msg{};

        for (int i = 0; i < platform_common::BUTTON_COUNT; i++)
        {
            input.buttons[i].changed = false;
        }

        while (PeekMessage(&msg, window, 0, 0, PM_REMOVE))
        {
            switch (msg.message)
            {
            case WM_KEYUP:
            case WM_KEYDOWN:
                {
                    const unsigned int vk_code = static_cast<unsigned int>(msg.wParam);
                    const bool is_down = (msg.lParam & (1 << 31)) == 0;

                    switch (vk_code)
                    {
                        // Player Controller one
                    PROCESS_BUTTON(platform_common::BUTTON_UP, VK_UP);
                    PROCESS_BUTTON(platform_common::BUTTON_DOWN, VK_DOWN);

                        // Player Controller two
                    PROCESS_BUTTON(platform_common::BUTTON_W, 'W');
                    PROCESS_BUTTON(platform_common::BUTTON_S, 'S');

                        // Menu Controller
                    PROCESS_BUTTON(platform_common::BUTTON_LEFT, VK_LEFT);
                    PROCESS_BUTTON(platform_common::BUTTON_RIGHT, VK_RIGHT);
                    PROCESS_BUTTON(platform_common::BUTTON_ENTER, VK_RETURN);
                    }
                }
                break;
            default:
                {
                    TranslateMessage(&msg);
                    DispatchMessage(&msg);
                }
                break;
            }
        }

        renderer render(render_state_t);
        render.clear_screen(BG_COLOR);

        game game(render_state_t, render);
        game.simulate(input, delta_time);

        render.render_frame(device_context);

        LARGE_INTEGER frame_end_time{};
        QueryPerformanceCounter(&frame_end_time);
        delta_time = static_cast<float>(frame_end_time.QuadPart - frame_begin_time.QuadPart) / performance_frequency;
        frame_begin_time = frame_end_time;
    }
}
