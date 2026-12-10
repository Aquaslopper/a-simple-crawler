#pragma once

#include "raylib.h"

#include <cmath>

// The game is drawn on a fixed 1920x1080 canvas: the cartoon PC overlay plus
// the crawler view rendered into the transparent screen cut-out.
static const int SCREEN_W = 1920;
static const int SCREEN_H = 1080;
static const int VIEW_X = 612;
static const int VIEW_Y = 202;
static const int VIEW_W = 698;
static const int VIEW_H = 505;

// Chipped key in the cartoon keyboard's top row; clicking it opens options.
static const Rectangle MENU_KEY = { 540.0f, 894.0f, 86.0f, 48.0f };
// Options panel, drawn inside the CRT's transparent screen cut-out.
static const Rectangle MENU_PANEL = { 648.0f, 246.0f, 612.0f, 424.0f };
static const Rectangle MENU_FULLSCREEN_ITEM = {
    MENU_PANEL.x + 26.0f, MENU_PANEL.y + 104.0f,
    MENU_PANEL.width - 52.0f, 64.0f
};

// Where the fixed canvas lands inside the window.
struct CanvasFit {
    float scale = 1.0f;
    float x = 0.0f;
    float y = 0.0f;
};

struct Overlay {
    bool optionsOpen = false;
    bool keyHover = false;
    bool fullscreenHover = false;
};

static CanvasFit FitCanvasToWindow() {
    const float scale = fminf((float)GetScreenWidth() / SCREEN_W,
                              (float)GetScreenHeight() / SCREEN_H);
    return CanvasFit{
        scale,
        ((float)GetScreenWidth() - SCREEN_W * scale) * 0.5f,
        ((float)GetScreenHeight() - SCREEN_H * scale) * 0.5f
    };
}

// Mouse in canvas (overlay pixel) space, so the painted key is the click
// target at any window size.
static Vector2 GetCanvasMouse(const CanvasFit &canvas) {
    if (canvas.scale <= 0.0f) return Vector2{ -1.0f, -1.0f };
    const Vector2 mouse = GetMousePosition();
    return Vector2{ (mouse.x - canvas.x)/canvas.scale, (mouse.y - canvas.y)/canvas.scale };
}

static void UpdateOverlay(Overlay &ui, const CanvasFit &canvas) {
    const Vector2 mouse = GetCanvasMouse(canvas);
    ui.keyHover = CheckCollisionPointRec(mouse, MENU_KEY);
    ui.fullscreenHover = ui.optionsOpen && CheckCollisionPointRec(mouse, MENU_FULLSCREEN_ITEM);

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;
    if (ui.keyHover) {
        ui.optionsOpen = !ui.optionsOpen;
    } else if (ui.fullscreenHover) {
        ToggleFullscreen();
    }
}

static void DrawOptionsMenu(bool fullscreen, bool fullscreenHover) {
    DrawRectangleRec(MENU_PANEL, Fade(BLACK, 0.9f));
    DrawRectangleLinesEx(MENU_PANEL, 3.0f, LIGHTGRAY);
    DrawText("OPTIONS", (int)MENU_PANEL.x + 26, (int)MENU_PANEL.y + 24, 36, RAYWHITE);
    DrawLine((int)MENU_PANEL.x + 26, (int)MENU_PANEL.y + 84,
             (int)(MENU_PANEL.x + MENU_PANEL.width) - 26, (int)MENU_PANEL.y + 84, GRAY);
    if (fullscreenHover) DrawRectangleRec(MENU_FULLSCREEN_ITEM, Fade(RAYWHITE, 0.12f));
    DrawText(TextFormat("FULLSCREEN: %s", fullscreen ? "ON" : "OFF"),
             (int)MENU_FULLSCREEN_ITEM.x + 22,
             (int)(MENU_FULLSCREEN_ITEM.y + (MENU_FULLSCREEN_ITEM.height - 28.0f)*0.5f),
             28, fullscreenHover ? WHITE : LIGHTGRAY);
    DrawText("CLICK THE KEY AGAIN TO CLOSE", (int)MENU_PANEL.x + 26,
             (int)(MENU_PANEL.y + MENU_PANEL.height) - 40, 18, GRAY);
}

// Draws the menu on the CRT glass (under the frame), then the overlay itself,
// then the key's hover outline on top.
static void DrawOverlay(const Texture2D &texture, const CanvasFit &canvas, const Overlay &ui) {
    if (ui.optionsOpen) {
        Camera2D canvasSpace = {};
        canvasSpace.offset = Vector2{ canvas.x, canvas.y };
        canvasSpace.zoom = canvas.scale;
        BeginMode2D(canvasSpace);
        DrawOptionsMenu(IsWindowFullscreen(), ui.fullscreenHover);
        EndMode2D();
    }
    DrawTexturePro(
        texture,
        Rectangle{ 0.0f, 0.0f, (float)texture.width, (float)texture.height },
        Rectangle{ canvas.x, canvas.y, SCREEN_W * canvas.scale, SCREEN_H * canvas.scale },
        Vector2{ 0.0f, 0.0f }, 0.0f, WHITE
    );
    if (ui.keyHover) {
        DrawRectangleLinesEx(
            Rectangle{ canvas.x + MENU_KEY.x * canvas.scale, canvas.y + MENU_KEY.y * canvas.scale,
                       MENU_KEY.width * canvas.scale, MENU_KEY.height * canvas.scale },
            2.0f, RAYWHITE
        );
    }
}
