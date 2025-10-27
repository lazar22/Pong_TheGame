//
// Created by Lazar on 10/26/2025.
//

#ifndef GAME_H
#define GAME_H

#include "platform_common.h"
#include "renderer.h"

#define PROCESS_BUTTON(button, vk)\
                        case vk:\
                        {\
                            input.buttons[button].changed = is_down !=  input.buttons[button].is_down;\
                            input.buttons[button].is_down = is_down;\
                        }break;

enum GAME_MODE
{
    GAME_MENU,
    GAME_PLAY,
};

class game
{
    renderer render;
    RANDER_STATE render_state_t{};

public:
    explicit game(const RANDER_STATE& _render_state_t, const renderer& _render) : render{_render},
        render_state_t{_render_state_t}
    {
    }

    ~game() = default;

public:
    void simulate(const platform_common::INPUT& input, const float& delta_time);

private:
    static void simulate_player(float* player, float* player_dp, float player_ddp, float delta_time);

    static void simulate_ball();

    static bool aabb_vs_bbaa(const float& ball_p_x, const float& ball_p_y,
                             const float& player_position, const float& _border_size);

    static void count_down(void);
};

#endif //GAME_H
