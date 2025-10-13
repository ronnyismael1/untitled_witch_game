#include <raylib.h>
#include <math.h>
#include "ui.h"
#include "common.h"
#include "types.h"
#include "assets.h"

/* TODO:
    I think it will be good to eventually have this module
    be the entry point for all UI, and then splinter into
    respecive modules for specific overlays such as
    options, menu, inventory, hud, etc.
    ~
    Also a lot of nesting going on, but will flatten when
    we are more modular in UI.
    ~
    Yeah this is getting a lot need to abstract.
*/

#define PULSE_COLOR(color, lb, ub, rate) \
    (Fade((color), (lb) + (((ub) - (lb)) * (0.5f + 0.5f * sinf((2.0f * PI / (rate)) * GetTime())))))

#define open_overlay(ovl) do \
    { \
        ui->currentOverlay = ovl; \
        ui->game_is_paused = true; \
        EnableCursor();\
    } while(0)

#define resume_gameplay() do \
    { \
        ui->currentOverlay = NONE; \
        ui->game_is_paused = false; \
        DisableCursor();\
    } while(0)

static bool
ui_rect_clicked(Rectangle r)
{
    Vector2 m = GetMousePosition();
    return (CheckCollisionPointRec(m, r) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON));
}

static inline Rectangle
title_btn_rect(int index)
{
    const float W = 400.0f;
    const float H = 50.0f;
    const float TOP_OFFSET = 50.0f;
    const float VERT_GAP = 60.0f;
    const float cx = (float)GetRenderWidth()  * 0.5f;
    const float cy = (float)GetRenderHeight() * 0.5f;
    const float x  = cx - (W * 0.5f);
    const float y  = cy + (TOP_OFFSET + VERT_GAP * index);
    return (Rectangle){ x, y, W, H };
}
static Rectangle title_start_rect(void)   { return title_btn_rect(0); }
static Rectangle title_options_rect(void) { return title_btn_rect(1); }
static Rectangle title_quit_rect(void)    { return title_btn_rect(2); }


static inline Rectangle
pause_menu_btn_rect(int index)
{
    const float W = 400.0f;
    const float H = 50.0f;
    const float TOP_OFFSET = 50.0f;
    const float VERT_GAP = 60.0f;
    const float cx = (float)GetRenderWidth()  * 0.5f;
    const float cy = (float)GetRenderHeight() * 0.5f;
    const float x  = cx - (W * 0.5f);
    const float y  = cy + (TOP_OFFSET + VERT_GAP * index);
    return (Rectangle){ x, y, W, H };
}
static Rectangle pause_menu_resume_rect(void)  { return pause_menu_btn_rect(0); }
static Rectangle pause_menu_quit_rect(void)    { return pause_menu_btn_rect(1); }


static void
draw_texture_cover(Texture2D tex, float zoom, float panX, float panY)
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    float tw = (float)tex.width;
    float th = (float)tex.height;

    float scale = fmaxf(sw / tw, sh / th) * zoom;
    float dw = tw * scale;
    float dh = th * scale;

    Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle dst =
    {
        sw * 0.5f - dw * 0.5f + panX,
        sh * 0.5f - dh * 0.5f + panY,
        dw, dh
    };
    DrawTexturePro(tex, src, dst, (Vector2){0,0}, 0.0f, WHITE);
}

static void
ui_draw_button(Button* btn)
{
    Vector2 mouse = GetMousePosition();
    btn->is_hovered = CheckCollisionPointRec(mouse, btn->bounds);
    btn->is_pressed = btn->is_hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    if (btn->is_hovered)
    {
        if (btn->is_pressed)
        {
            DrawRectangleRec(btn->bounds, DARKGRAY);
        }
        else
        {
            DrawRectangleRec(btn->bounds, LIGHTGRAY);
        }
    }
    else
    {
        DrawRectangleRec(btn->bounds, RAYWHITE);
    }
    DrawRectangleLinesEx(btn->bounds, 2, BLACK);
    int font_size = 40;
    int text_width = MeasureText(btn->label, font_size);
    int text_x = (int)(btn->bounds.x + (btn->bounds.width - text_width) / 2);
    int text_y = (int)(btn->bounds.y + (btn->bounds.height - font_size) / 2);
    DrawText(btn->label, text_x, text_y, font_size, BLACK);
}

static inline float
clamp01(float x)
{
    return ((x < 0.f) ? 0.f : (x > 1.f) ? 1.f : x);
}

static inline float
smooth01(float x)
{
    x = clamp01(x);
    return (x * x * (3.f - 2.f * x));
}

static void
draw_witch_hat(const Assets* assets,
               int screen_width,
               const char* title,
               int font_size_title,
               int x_title,
               int y_title,
               float alpha01)
{
    Texture2D hat = assets_get(assets, ASSET_TEXURE, TEXTURE_WITCH_HAT);
    if (hat.id)
    {
        const float max_width_px  = screen_width * 0.10f;  // ≤ 10% of screen width
        const float max_height_px = 96.0f;                 // ≤ 96 px tall

        /* uniform scale to preserve aspect ratio */
        const float src_width  = (float)hat.width;
        const float src_height = (float)hat.height;
        const float scale_x    = max_width_px  / src_width;
        const float scale_y    = max_height_px / src_height;
        const float scale      = (scale_x < scale_y) ? (scale_x) : (scale_y);

        const float draw_width  = src_width  * scale;
        const float draw_height = src_height * scale;

        /* position it */
        const float gap_px          = 6.0f;
        const int   title_width     = MeasureText(title, font_size_title);
        const float title_right_x   = (float)x_title + (float)title_width;
        const float title_gap_px    = -50.0f;
        const float dst_x           = title_right_x + title_gap_px;
        const float dst_y           = (float)y_title - gap_px - draw_height;

        Rectangle src = (Rectangle){ 0, 0, src_width, src_height };
        Rectangle dst = (Rectangle){ dst_x, dst_y, draw_width, draw_height };
        Color tint = WHITE; tint.a = (unsigned char)(255.0f * clamp01(alpha01));
        DrawTexturePro(hat, src, dst, (Vector2){0, 0}, 0.0f, tint);
    }
}

static void
draw_boarding_screen(const Assets* assets)
{
    int screen_width  = GetScreenWidth();
    int screen_height = GetScreenHeight();

    DrawRectangle(0, 0, screen_width, screen_height, BLACK);

    const char* title   = GAME_NAME;
    const char* prompt  = "Press any key";

    const int font_size_title  = 60;
    const int font_size_prompt = 24;
    const int gap = 20;

    const int block_height = font_size_title + gap + font_size_prompt;
    const int top = (int)(screen_height * 0.5f - block_height * 0.5f);

    const int x_title = (int)(screen_width * 0.5f - MeasureText(title, font_size_title)  * 0.5f);
    const int y_title = top;

    const int x_prompt = (int)(screen_width * 0.5f - MeasureText(prompt, font_size_prompt) * 0.5f);
    const int y_prompt = y_title + font_size_title + gap;

    const double t = GetTime();
    const float  fade_dur  = 1.0f;
    const float  start_at  = 2.0f;
    const float  gap_after_title = 1.8f;
    const float  gap_after_hat   = 6.2f;
    const float  t0 = start_at;              /* title start */
    const float  t1 = t0 + gap_after_title;  /* hat start */
    const float  t2 = t1 + gap_after_hat;    /* prompt start */

    const float a_title  = smooth01((float)(t - t0) / fade_dur);
    const float a_hat    = smooth01((float)(t - t1) / fade_dur);
    const float a_prompt = smooth01((float)(t - t2) / fade_dur);

    Color title_col = RAYWHITE; title_col.a = (unsigned char)(255.0f * clamp01(a_title));
    DrawText(title, x_title, y_title, font_size_title, title_col);

    draw_witch_hat(assets, screen_width, title, font_size_title, x_title, y_title, a_hat);

    Color pulse = PULSE_COLOR(GRAY, 0.1f, 1.0f, 3.0f);
    pulse.a = (unsigned char)((float)pulse.a * clamp01(a_prompt));
    DrawText(prompt, x_prompt, y_prompt, font_size_prompt, pulse);
}

static void
draw_title_screen(const Assets* asset)
{
    int screen_width  = GetRenderWidth();
    int screen_height = GetRenderHeight();

    Texture2D bg = {};
    if (0 < asset->ui_bgs_count)
    {
        const float period = 20.0f;
        int idx = (int)(GetTime() / period) % asset->ui_bgs_count;
        bg = asset->ui_bgs[idx];
    }

    /* subtle animation */
    float t = (float)GetTime();
    float zoom = 1.03f + (0.02f * sinf(t * 0.15f)); /* slow in/out */
    float panX = 8.0f * sinf(t * 0.15f);
    float panY = 6.0f * cosf(t * 0.12f);

    if (bg.id)
    {
        draw_texture_cover(bg, zoom, panX, panY);
    }
    else
    {
        DrawRectangle(0, 0, screen_width, screen_height, BLACK);
    }

    DrawRectangle(0, 0, screen_width, screen_height, Fade(BLACK, 0.6f));

    const char* title = GAME_NAME;
    int font_size_title = 100;
    int x_title = (screen_width - MeasureText(title, font_size_title)) / 2;
    int y_title = (screen_height - font_size_title) / 2 - 40;
    DrawText(title, x_title, y_title, font_size_title, RAYWHITE);

    Button start_btn{};
    start_btn.bounds = title_start_rect();
    start_btn.label  = "Start Game";
    ui_draw_button(&start_btn);

    Button options_btn{};
    options_btn.bounds = title_options_rect();
    options_btn.label  = "Options";
    ui_draw_button(&options_btn);

    Button quit_btn{};
    quit_btn.bounds = title_quit_rect();
    quit_btn.label  = "Quit Game";
    ui_draw_button(&quit_btn);
}

static void
draw_ending_screen(const Assets* assets)
{
    ClearBackground(BLACK);

    int screen_width  = GetRenderWidth();
    int screen_height = GetRenderHeight();

    Texture2D goodbye_cat = assets_get(assets, ASSET_TEXURE, TEXTURE_GOODBYE_CAT);
    if (goodbye_cat.id)
    {
        float scale = 0.12f;
        float x = (screen_width - goodbye_cat.width * scale) / 2.0f;
        float y = (screen_height - goodbye_cat.height * scale) / 2.0f;
        DrawTextureEx(goodbye_cat, (Vector2){x, y}, 0.0f, scale, WHITE);
    }
}

static void
draw_options_overlay(void)
{
    int screen_width  = GetRenderWidth();
    int screen_height = GetRenderHeight();

    DrawRectangle(0, 0, screen_width, screen_height, Fade(DARKGRAY, 0.9f));

    const char* title = "Options";
    int font_size_title = 36;
    int x_title = (screen_width - MeasureText(title, font_size_title)) / 2;
    int y_title = (screen_height - font_size_title) / 2 - 40;
    DrawText(title, x_title, y_title, font_size_title, RAYWHITE);

/* Options Button */
    Button resume_btn{};
    resume_btn.bounds = pause_menu_resume_rect();
    resume_btn.label  = "Resume Game";
    ui_draw_button(&resume_btn);

/* Quit to Title Button */
    Button quit_to_title_btn{};
    quit_to_title_btn.bounds = pause_menu_quit_rect();
    quit_to_title_btn.label  = "Quit to Title";
    ui_draw_button(&quit_to_title_btn);
}

static void
dynamic_draw_hud_bottom_bar(Texture2D tex,
                            int sw, int sh,
                            float current)
{
    if (!tex.id) return;

    float fill = current / 100.0f;
    if (fill <= 0.0f) return;
    if (fill > 1.0f)  fill = 1.0f;

    static unsigned int cached_ids[16];
    static float cached_top[16];
    static float cached_h[16];
    static int cached_n = 0;

    float bar_top_px = 0.0f;
    float bar_h_px   = (float)tex.height;

    int idx = -1;
    for (int i = 0; i < cached_n; ++i)
    {

        if (cached_ids[i] == tex.id)
        {
            idx = i;
            break;
        }
    }

    if (0 <= idx)
    {
        bar_top_px = cached_top[idx];
        bar_h_px   = cached_h[idx];
    }
    else
    {
        Image img = LoadImageFromTexture(tex);
        if (img.data)
        {
            Color *px = LoadImageColors(img);
            int top = img.height, bottom = -1;
            const int w = img.width, h = img.height;
            for (int y = 0; y < h; ++y)
            {
                const int row = y * w;
                for (int x = 0; x < w; ++x)
                {
                    if (px[row + x].a > 8)
                    {
                        if (y < top)    top = y;
                        if (y > bottom) bottom = y;
                    }
                }
            }
            if (top <= bottom)
            {
                bar_top_px = (float)top;
                bar_h_px   = (float)(bottom - top + 1);
            }
            else
            {
                bar_top_px = 0.0f;
                bar_h_px   = (float)h;
            }
            UnloadImageColors(px);
            UnloadImage(img);
        }

        if (cached_n < (int)(sizeof cached_ids / sizeof cached_ids[0]))
        {
            cached_ids[cached_n] = tex.id;
            cached_top[cached_n] = bar_top_px;
            cached_h[cached_n]   = bar_h_px;
            cached_n++;
        }
    }

    float scale = 3.0f;
    float base_x = floorf((sw - tex.width  * scale) / 2.0f);
    float base_y = floorf(sh - tex.height * scale);

    float src_h = bar_h_px * fill;
    Rectangle src =
    {
        .x = 0.0f,
        .y = bar_top_px + (bar_h_px - src_h),
        .width  = (float)tex.width,
        .height = src_h
    };

    float dst_h = src_h * scale;
    float bar_top_screen = base_y + bar_top_px * scale;
    Rectangle dst = {
        .x = base_x,
        .y = floorf(bar_top_screen + (bar_h_px * scale - dst_h)),
        .width  = tex.width * scale,
        .height = dst_h
    };

    DrawTexturePro(tex, src, dst, (Vector2){0,0}, 0.0f, WHITE);
}

static int
draw_hud_bottom_bar(Texture2D hud_item, int sw, int sh)
{
    int res = -1;

    float scale = 3.0f;
    float x = 0.0f;
    float y = 0.0f;

    if (!hud_item.id)
    {
        TraceLog(LOG_WARNING, "UI: Failed to load HUD item %u", hud_item.id);
        goto exit;
    }

    x = floorf((sw - hud_item.width * scale) / 2.0f);
    y = floorf(sh - hud_item.height * scale);

    DrawTextureEx(hud_item, (Vector2){x, y}, 0.0f, scale, WHITE);

    res = 0;
exit:
    return res;
}

static void
draw_hud(const Assets* assets, const Entity* player)
{
    int screen_width  = GetRenderWidth();
    int screen_height = GetRenderHeight();

    Texture2D hud_back          = assets_get(assets, ASSET_HUD, HUD_BACK);
    Texture2D hud_front         = assets_get(assets, ASSET_HUD, HUD_FRONT);
    Texture2D hud_exp_bar       = assets_get(assets, ASSET_HUD, HUD_EXP_BAR);
    Texture2D hud_left_angel    = assets_get(assets, ASSET_HUD, HUD_LEFT_ANGEL);
    Texture2D hud_right_demon   = assets_get(assets, ASSET_HUD, HUD_RIGHT_DEMON);
    Texture2D hud_hp_bar_var1   = assets_get(assets, ASSET_HUD, HUD_HP_BAR_VAR1);
    Texture2D hud_mana_bar_var1 = assets_get(assets, ASSET_HUD, HUD_MANA_BAR_VAR1);
    Texture2D hud_skill_slots   = assets_get(assets, ASSET_HUD, HUD_SKILL_SLOTS);

    draw_hud_bottom_bar(hud_back, screen_width, screen_height);
    draw_hud_bottom_bar(hud_exp_bar, screen_width, screen_height);
    draw_hud_bottom_bar(hud_left_angel, screen_width, screen_height);
    draw_hud_bottom_bar(hud_right_demon, screen_width, screen_height);
    draw_hud_bottom_bar(hud_skill_slots, screen_width, screen_height);

    dynamic_draw_hud_bottom_bar(hud_hp_bar_var1, screen_width, screen_height, player->health);
    dynamic_draw_hud_bottom_bar(hud_mana_bar_var1, screen_width, screen_height, player->mana);

    draw_hud_bottom_bar(hud_front, screen_width, screen_height);
}

void
ui_update(UI* ui, Assets* asset)
{
    /* need to remove this check later */
    ui->game_is_paused = (ui->currentScreen != GAMEPLAY) || (ui->currentOverlay != NONE);

    /* Stateless Button Presses */
    {
        if (IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed(); // ToggleFullscreen();
    }

    if (BOARDING == ui->currentScreen)
    {
        if ((0 != GetKeyPressed()) && (!IsKeyPressed(KEY_F11)))
        {
            if (IsAudioDeviceReady()) PlaySound(assets_click(asset));
            ui->currentScreen = TITLE;
        }
    }

    if (TITLE == ui->currentScreen)
    {
        if (ui_rect_clicked(title_start_rect()))
        {
            if (IsAudioDeviceReady()) PlaySound(assets_click(asset));
            ui->currentScreen  = GAMEPLAY;
            ui->currentOverlay = NONE;
            ui->game_is_paused = false;
            // camera_sync_viewport(cam);
            DisableCursor();
        }
        if (ui_rect_clicked(title_options_rect()))
        {
            if (IsAudioDeviceReady()) PlaySound(assets_click(asset));
        }
        if (ui_rect_clicked(title_quit_rect()))
        {
            if (IsAudioDeviceReady()) PlaySound(assets_click(asset));
            ui->currentScreen = ENDING;
            ui->currentOverlay = NONE;
            ui->game_is_paused = true;
        }
    }

    if (GAMEPLAY == ui->currentScreen)
    {
        if (NONE == ui->currentOverlay)
        {
            if (IsKeyPressed(KEY_ESCAPE)) open_overlay(OPTIONS);
            if (IsKeyPressed(KEY_I)) open_overlay(INVENTORY);
        }
        else if (OPTIONS == ui->currentOverlay)
        {
            if (IsKeyPressed(KEY_ESCAPE) || ui_rect_clicked(pause_menu_resume_rect())) resume_gameplay();
            if (ui_rect_clicked(pause_menu_quit_rect()))
            {
                if (IsAudioDeviceReady()) PlaySound(assets_click(asset));
                ui->currentScreen  = TITLE;
                ui->currentOverlay = NONE;
                ui->game_is_paused = true;
                EnableCursor();
            }
        }
        else if (INVENTORY == ui->currentOverlay)
        {
            if (IsKeyPressed(KEY_ESCAPE)) resume_gameplay();
        }
    }

    if (ENDING == ui->currentScreen)
    {
        static float timer = 0.0f;
        timer += GetFrameTime();
        if (0.5f <= timer)
        {
            CloseWindow();
        }
    }
}

void
ui_render(const UI* ui, const Assets* asset, const Entity* player)
{
    switch (ui->currentScreen)
    {
        case BOARDING:
        {
            draw_boarding_screen(asset);
        } break;

        case TITLE:
        {
            draw_title_screen(asset);
        } break;

        case GAMEPLAY:
        {
            if (NONE == ui->currentOverlay)
            {
                draw_hud(asset, player);
            }
            if (OPTIONS == ui->currentOverlay)
            {
                draw_options_overlay();
            }
            if (INVENTORY == ui->currentOverlay)
            {

            }
        } break;

        case ENDING:
        {
            draw_ending_screen(asset);
        } break;

        default: break;
    }
}

