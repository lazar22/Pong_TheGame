//
// Created by Lazar on 10/26/2025.
//

#include "game.h"

#include <string>

#define IS_DOWN(button) input.buttons[button].is_down
#define IS_PRESSED(button) (input.buttons[button].is_down && input.buttons[button].changed)
#define IS_RELEASED(button) (!input.buttons[button].is_down && input.buttons[button].changed)

static constexpr float border_size = {80.0f};

static constexpr float player_speed{2000.0f};
static constexpr float player_velocity{10.0f};
static constexpr float player_wall_bounce{-0.5f};

static constexpr float ai_speed{1300.0f};

static constexpr float arena_size_x{85.0f};
static constexpr float arena_size_y{45.0f};

static constexpr float player_half_size_x{2.5f};
static constexpr float player_half_size_y{12.0f};

static constexpr float ball_half_size{1.0f};
static constexpr float ball_wall_bounce{-1.0f};
static constexpr float ball_coefficient{0.75f};
static constexpr float ball_initial_speed{130.0f};

static constexpr float text_bg_position_x = 0;
static constexpr float text_bg_position_y = 11;
static constexpr float text_bg_width = 60;
static constexpr float text_bg_height = 10;

static constexpr float text_pos_x = -40;
static constexpr float text_pos_y = 13;
static constexpr float text_size = 1.0f;

static constexpr unsigned text_selected_color = 0xff0000;
static constexpr unsigned text_color = 0xcccccc;

static float player_one_position{0};
static float player_one_ddp{0.0f};
static float player_one_dp{0};

static float player_two_position{0};
static float player_two_ddp{0.0f};
static float player_two_dp{0};

static float ball_position_x{0};
static float ball_position_y{0};
static float ball_dp_x{130};
static float ball_dp_y{0};

static int player_one_score{0};
static int player_two_score{0};

static bool single_player{false};

// Countdown state
static bool is_counting_down{false};
static float countdown_timer{0.0f};
static int countdown_value{0};

static GAME_MODE current_game_mode{GAME_MENU};
static int hot_btn{GAME_MENU};

// Pending launch direction after countdown (-1 = left, +1 = right)
static int pending_ball_dir_x{0};

void game::simulate(const platform_common::INPUT& input, const float& delta_time)
{
        render.clear_screen(BG_COLOR);
        render.draw_fixed_rectangle({0, 0, arena_size_x, arena_size_y}, 0xffaa33);

        if (current_game_mode == GAME_PLAY)
        {
                player_one_ddp = 0.0f;
                player_two_ddp = 0.0f;

                if (single_player)
                {
                        if (IS_DOWN(platform_common::BUTTON_UP))
                        {
                                player_one_ddp += player_speed;
                        }

                        if (IS_DOWN(platform_common::BUTTON_DOWN))
                        {
                                player_one_ddp -= player_speed;
                        }
                }
                else
                {
                        player_one_ddp = (ball_position_y - player_one_position) * ai_speed;
                        if (player_one_ddp > ai_speed)
                        {
                                player_one_ddp = ai_speed;
                        }

                        if (player_one_ddp < -ai_speed)
                        {
                                player_one_ddp = -ai_speed;
                        }
                }

                if (IS_DOWN(platform_common::BUTTON_W))
                        player_two_ddp += player_speed;

                if (IS_DOWN(platform_common::BUTTON_S))
                        player_two_ddp -= player_speed;

                simulate_player(&player_one_position, &player_one_dp, player_one_ddp, delta_time);
                simulate_player(&player_two_position, &player_two_dp, player_two_ddp, delta_time);

                if (is_counting_down)
                {
                        render.draw_fixed_rectangle({ball_position_x, ball_position_y, ball_half_size, ball_half_size},
                                                    0xffffff);
                        render.draw_text_number(countdown_value, 0, 0, 3.0f, 0xffffff);

                        countdown_timer -= delta_time;
                        if (countdown_timer <= 0.0f)
                        {
                                countdown_value--;
                                countdown_timer = 1.0f;
                        }

                        if (countdown_value <= 0)
                        {
                                is_counting_down = false;
                                if (pending_ball_dir_x == 0)
                                {
                                        pending_ball_dir_x = (ball_dp_x >= 0.0f) ? 1 : -1;
                                }
                                ball_dp_x = static_cast<float>(pending_ball_dir_x) * ball_initial_speed;
                                ball_dp_y = 0.0f;
                                pending_ball_dir_x = 0;
                        }
                }
                else
                {
                        ball_position_x += ball_dp_x * delta_time;
                        ball_position_y += ball_dp_y * delta_time;

                        simulate_ball();

                        // Render The Ball
                        render.draw_fixed_rectangle({ball_position_x, ball_position_y, ball_half_size, ball_half_size},
                                                    0xffffff);
                }

                // Render the Scores
                render.draw_text_number(player_one_score % 10, -10, 40, 1.0f, 0xff0000);
                render.draw_text_number(player_one_score / 10, -15, 40, 1.0f, 0xff0000);

                render.draw_text_number(player_two_score % 10, 15, 40, 1.0f, 0xff0000);
                render.draw_text_number(player_two_score / 10, 10, 40, 1.0f, 0xff0000);

                // Render Players
                render.draw_fixed_rectangle({
                                                    border_size, player_one_position, player_half_size_x,
                                                    player_half_size_y
                                            }, 0xff0000);
                render.draw_fixed_rectangle({-border_size, player_two_position, player_half_size_x, player_half_size_y},
                                            0xff0000);
        }
        else if (current_game_mode == GAME_MENU)
        {
                if (IS_PRESSED(platform_common::BUTTON_LEFT) || IS_PRESSED(platform_common::BUTTON_RIGHT))
                {
                        hot_btn = !hot_btn;
                }

                if (IS_PRESSED(platform_common::BUTTON_ENTER))
                {
                        current_game_mode = GAME_PLAY;
                        single_player = hot_btn ? true : false;

                        // Start a countdown before the first serve
                        pending_ball_dir_x = +1; // serve to the right by default
                        count_down();
                }


                if (hot_btn == GAME_MENU)
                {
                        render.draw_fixed_rectangle({
                                                            text_bg_position_x, text_bg_position_y, text_bg_width,
                                                            text_bg_height
                                                    },
                                                    text_selected_color);
                        render.draw_fixed_rectangle({
                                                            text_bg_position_x, -text_bg_position_y, text_bg_width,
                                                            text_bg_height
                                                    },
                                                    text_color);

                        render.draw_digital_text("SINGLE PLAYER", text_pos_x, text_pos_y, text_size, 0xffffff);
                        render.draw_digital_text("MULTI PLAYER", text_pos_x, -text_pos_y, text_size, 0xffffff);
                }
                else
                {
                        render.draw_fixed_rectangle({0, 11, 20, 10}, 0xff0000);
                        render.draw_fixed_rectangle({0, -11, 20, 10}, 0xffcccc);

                        render.draw_fixed_rectangle({
                                                            text_bg_position_x, text_bg_position_y, text_bg_width,
                                                            text_bg_height
                                                    },
                                                    text_color);
                        render.draw_fixed_rectangle({
                                                            text_bg_position_x, -text_bg_position_y, text_bg_width,
                                                            text_bg_height
                                                    },
                                                    text_selected_color);

                        render.draw_digital_text("SINGLE PLAYER", text_pos_x, text_pos_y, text_size, 0xffffff);
                        render.draw_digital_text("MULTI PLAYER", text_pos_x, -text_pos_y, text_size, 0xffffff);
                }
        }
}

void game::simulate_player(float* player, float* player_dp, float player_ddp, const float delta_time)
{
        player_ddp -= *player_dp * player_velocity;

        *player += *player_dp * delta_time + player_ddp * delta_time * delta_time * 0.5f;
        *player_dp += player_ddp * delta_time;

        if (*player + player_half_size_y > arena_size_y)
        {
                *player = arena_size_y - player_half_size_y;
                *player_dp *= player_wall_bounce;
        }
        else if (*player - player_half_size_y < -arena_size_y)
        {
                *player = -arena_size_y + player_half_size_y;
                *player_dp *= player_wall_bounce;
        }
}

void game::simulate_ball()
{
        if (aabb_vs_bbaa(ball_position_x, ball_position_y, player_one_position, border_size))
        {
                ball_position_x = border_size - player_half_size_x - ball_half_size;
                ball_dp_x *= ball_wall_bounce;
                ball_dp_y = player_one_dp * ball_coefficient;
        }
        else if (aabb_vs_bbaa(ball_position_x, ball_position_y, player_two_position, -border_size))
        {
                ball_position_x = -border_size + player_half_size_x + ball_half_size;
                ball_dp_x *= ball_wall_bounce;
                ball_dp_y = player_two_dp * ball_coefficient;
        }

        if (ball_position_y + ball_half_size > arena_size_y)
        {
                ball_position_y = arena_size_y - ball_half_size;
                ball_dp_y *= ball_wall_bounce;
        }
        else if (ball_position_y - ball_half_size < -arena_size_y)
        {
                ball_position_y = -arena_size_y + ball_half_size;
                ball_dp_y *= ball_wall_bounce;
        }

        if (ball_position_x + ball_half_size > border_size)
        {
                player_one_score++;
                pending_ball_dir_x = -1;
                count_down();
        }
        else if (ball_position_x - ball_half_size < -border_size)
        {
                player_two_score++;
                pending_ball_dir_x = +1;
                count_down();
        }
}

bool game::aabb_vs_bbaa(const float& ball_p_x, const float& ball_p_y,
                        const float& player_position, const float& _border_size)
{
        return ball_p_x + ball_half_size > _border_size - player_half_size_x &&
                ball_p_x - ball_half_size < _border_size + player_half_size_x &&
                ball_p_y + ball_half_size > player_position - player_half_size_y &&
                ball_p_y - ball_half_size < player_position + player_half_size_y;
}

void game::count_down()
{
        is_counting_down = true;
        countdown_value = 3;
        countdown_timer = 1.0f;

        ball_position_x = 0.0f;
        ball_position_y = 0.0f;
        ball_dp_x = 0.0f;
        ball_dp_y = 0.0f;
}
