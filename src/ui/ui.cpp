#include <raylib.h>
#include <math.h>
#include "ui.h"
#include "types.h"
#include "assets.h"
#include "camera.h"

/*
    I think it will be good to eventually have this module
    be the entry point for all UI, and then splinter into
    respecive modules for specific overlays such as
    options, menu, inventory, hud, etc.

    Also a lot of nesting going on, but will flatten when
    we are more modular in UI.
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

static bool
ui_button(Button* btn)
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
        DrawRectangleRec(btn->bounds, GRAY);
    }
    DrawRectangleLinesEx(btn->bounds, 2, BLACK);
    int font_size = 20;
    int text_width = MeasureText(btn->label, font_size);
    int text_x = (int)(btn->bounds.x + (btn->bounds.width - text_width) / 2);
    int text_y = (int)(btn->bounds.y + (btn->bounds.height - font_size) / 2);
    DrawText(btn->label, text_x, text_y, font_size, BLACK);
    return (btn->is_hovered && btn->is_pressed);
}

static void
draw_boarding_screen(void)
{
    int screen_width  = GetScreenWidth();
    int screen_height = GetScreenHeight();

    DrawRectangle(0, 0, screen_width, screen_height, BLACK);

    const char* title   = "Untitled Witch Game";
    const char* prompt  = "Press any key to continue...";

    const int font_size_title  = 60;
    const int font_size_prompt = 24;
    const int gap = 12;

    const int block_height = font_size_title + gap + font_size_prompt;
    const int top = (int)(screen_height * 0.5f - block_height * 0.5f);

    const int x_title = (int)(screen_width * 0.5f - MeasureText(title, font_size_title)  * 0.5f);
    const int y_title = top;

    const int x_prompt = (int)(screen_width * 0.5f - MeasureText(prompt, font_size_prompt) * 0.5f);
    const int y_prompt = y_title + font_size_title + gap;

    DrawText(title, x_title, y_title, font_size_title, RAYWHITE);
    DrawText(prompt, x_prompt, y_prompt, font_size_prompt, PULSE_COLOR(RAYWHITE, 0.1f, 1.0f, 1.5f));
}

static void
draw_title_screen(const UI* ui, const Assets* asset, CameraSys* cam)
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

    const char* title = "Untitled Witch Game";
    int font_size_title = 60;
    int x_title = (screen_width - MeasureText(title, font_size_title)) / 2;
    int y_title = (screen_height - font_size_title) / 2 - 40;
    DrawText(title, x_title, y_title, font_size_title, RAYWHITE);

    Button start_btn = { .bounds = { (float)(screen_width/2 - 100), (float)(screen_height/2 + 20), 200.0f, 50.0f }, .label = "Start Game" , false , false};

    if (ui_button(&start_btn))
    {
        ((UI*)ui)->currentScreen = GAMEPLAY;
        ((UI*)ui)->currentOverlay = NONE;
        ((UI*)ui)->game_is_paused = false;
        camera_sync_viewport(cam);
        DisableCursor();
    }
}

void
ui_update(UI* ui)
{
    /* need to remove this check later */
    ui->game_is_paused = (ui->currentScreen != GAMEPLAY) || (ui->currentOverlay != NONE);

    /* Stateless Button Presses */
    {
        /* NOTE:
         * I think for final implementation F11 makes more sense
         * to toggle fullscreen than borderless windowed. But for
         * my development workflow I prefer borderless windowed.
         */
        if (IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();
        // if (IsKeyPressed(KEY_F11)) ToggleFullscreen();
    }

    if (BOARDING == ui->currentScreen)
    {
        if ((0 != GetKeyPressed()) && (!IsKeyPressed(KEY_F11)))
        {
            ui->currentScreen = TITLE;
        }
    }

    if (TITLE == ui->currentScreen)
    {
    }

    if (GAMEPLAY == ui->currentScreen)
    {
        if (NONE == ui->currentOverlay)
        {
            if (IsKeyPressed(KEY_ESCAPE)) open_overlay(OPTIONS);
            if (IsKeyPressed(KEY_I)) open_overlay(INVENTORY);
        }

        if (OPTIONS == ui->currentOverlay)
        {
            if (IsKeyPressed(KEY_ESCAPE)) resume_gameplay();
        }

        if (INVENTORY == ui->currentOverlay)
        {
            if (IsKeyPressed(KEY_ESCAPE)) resume_gameplay();
        }
    }
}

void
ui_render(const UI* ui, const Assets* asset, CameraSys* cam)
{
    switch (ui->currentScreen)
    {
        case BOARDING:
        {
            draw_boarding_screen();
        } break;

        case TITLE:
        {
            draw_title_screen(ui, asset, cam);
        } break;

        case GAMEPLAY:
        {
            if (OPTIONS == ui->currentOverlay) {}
            if (INVENTORY == ui->currentOverlay) {}
        } break;

        case ENDING:
        {
        } break;

        default: break;
    }
}

