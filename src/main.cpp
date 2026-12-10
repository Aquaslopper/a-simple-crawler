#include "raylib.h"
#include "textures.h"
#include "levels.h"
#include "movement.h"

#include <cmath>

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

// left/right are texture-space edges as seen from outside each wall face.
static int GetWallPiece(int col, int row, int leftCol, int leftRow) {
    const int tile = DUNGEON_MAP[row][col];
    const int lc = col + leftCol, lr = row + leftRow;
    const int rc = col - leftCol, rr = row - leftRow;
    const bool leftContinues = lc >= 0 && lc < MAP_W && lr >= 0 && lr < MAP_H &&
                               DUNGEON_MAP[lr][lc] == tile;
    const bool rightContinues = rc >= 0 && rc < MAP_W && rr >= 0 && rr < MAP_H &&
                                DUNGEON_MAP[rr][rc] == tile;
    if (!leftContinues && !rightContinues) return PIECE_BOTH;
    if (!leftContinues) return PIECE_LEFT;
    if (!rightContinues) return PIECE_RIGHT;
    return PIECE_CENTER;
}

int main() {
    // The window can be resized; the fixed 1920x1080 canvas is scaled to fit.
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_W, SCREEN_H, "a-simple-crawler");
    SetTargetFPS(60);

    Texture2D tileTextures[TILE_COUNT];
    Model tileModels[TILE_COUNT];
    for (int i = 0; i < TILE_COUNT; i++) {
        tileTextures[i] = LoadTexture(TILE_TEXTURE_PATHS[i]);
        if (IsFloorTile(i)) {
            tileModels[i] = LoadModelFromMesh(GenMeshCube(1.0f, 0.02f, 1.0f));
        } else {
            tileModels[i] = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));
        }
        SetMaterialTexture(&tileModels[i].materials[0], MATERIAL_MAP_DIFFUSE, tileTextures[i]);
    }
    // Rotate the horizontal plane +90 degrees around X: top of the image
    // becomes +Y, its normal becomes +Z. Yaw below orients each wall face.
    const Matrix wallFaceRotation = {
        1, 0,  0, 0,
        0, 0, -1, 0,
        0, 1,  0, 0,
        0, 0,  0, 1
    };
    Texture2D stonePieceTextures[PIECE_COUNT];
    Model stonePieceModels[PIECE_COUNT];
    Texture2D sandPieceTextures[PIECE_COUNT];
    Model sandPieceModels[PIECE_COUNT];
    for (int i = 0; i < PIECE_COUNT; i++) {
        stonePieceTextures[i] = LoadTexture(WALL_STONE_PIECES[i]);
        stonePieceModels[i] = LoadModelFromMesh(GenMeshPlane(1.0f, 1.0f, 1, 1));
        stonePieceModels[i].transform = wallFaceRotation;
        SetMaterialTexture(&stonePieceModels[i].materials[0], MATERIAL_MAP_DIFFUSE, stonePieceTextures[i]);
        sandPieceTextures[i] = LoadTexture(WALL_SAND_PIECES[i]);
        sandPieceModels[i] = LoadModelFromMesh(GenMeshPlane(1.0f, 1.0f, 1, 1));
        sandPieceModels[i].transform = wallFaceRotation;
        SetMaterialTexture(&sandPieceModels[i].materials[0], MATERIAL_MAP_DIFFUSE, sandPieceTextures[i]);
    }
    Texture2D ceilingTextures[CEILING_COUNT];
    Model ceilingModels[CEILING_COUNT];
    for (int i = 0; i < CEILING_COUNT; i++) {
        ceilingTextures[i] = LoadTexture(CEILING_PATHS[i]);
        ceilingModels[i] = LoadModelFromMesh(GenMeshCube(1.0f, 0.02f, 1.0f));
        SetMaterialTexture(&ceilingModels[i].materials[0], MATERIAL_MAP_DIFFUSE, ceilingTextures[i]);
    }
    Texture2D overlay = LoadTexture("img/overlay.png");
    RenderTexture2D viewTarget = LoadRenderTexture(VIEW_W, VIEW_H);

    Camera3D camera = {};
    camera.position = Vector3{ 5.5f, 0.5f, 5.5f };
    camera.target = Vector3{ 3.0f, 0.5f, 4.5f };
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = 50.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Player player;
    bool optionsOpen = false;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (!optionsOpen) UpdateMovement(player, camera, dt);

        BeginTextureMode(viewTarget);
        ClearBackground(BLACK);
        BeginMode3D(camera);
        for (int row = 0; row < MAP_H; row++) {
            for (int col = 0; col < MAP_W; col++) {
                float x = (float)col + 0.5f;
                float z = (float)row + 0.5f;
                int tile = DUNGEON_MAP[row][col];
                if (IsWallTile(tile)) {
                    if (HasWallPieces(tile)) {
                        // South, east, north, west: skip faces hidden by walls.
                        static const int dx[4] = {0, 1, 0, -1};
                        static const int dz[4] = {1, 0, -1, 0};
                        for (int face = 0; face < 4; face++) {
                            const int nc = col + dx[face], nr = row + dz[face];
                            if (nc < 0 || nc >= MAP_W || nr < 0 || nr >= MAP_H ||
                                IsWallTile(DUNGEON_MAP[nr][nc])) continue;
                            const int piece = GetWallPiece(col, row, -dz[face], dx[face]);
                            const Model wallFace = tile == TILE_WALL_STONE ?
                                stonePieceModels[piece] : sandPieceModels[piece];
                            DrawModelEx(wallFace,
                                Vector3{x + dx[face]*0.5f, 0.5f, z + dz[face]*0.5f},
                                Vector3{0.0f, 1.0f, 0.0f}, face*90.0f,
                                Vector3{1.0f, 1.0f, 1.0f}, WHITE);
                        }
                    } else {
                        DrawModel(tileModels[tile], Vector3{x, 0.5f, z}, 1.0f, WHITE);
                    }
                } else {
                    DrawModel(tileModels[tile], Vector3{ x, -0.01f, z }, 1.0f, WHITE);
                    DrawModel(ceilingModels[CEILING_MAP[row][col]], Vector3{ x, 1.01f, z }, 1.0f, WHITE);
                }
            }
        }
        EndMode3D();
        EndTextureMode();

        // Fit the fixed 1920x1080 canvas (overlay + crawler view) into the
        // window, centred and aspect-preserving. Textures are drawn 1:1 at
        // scale 1.0 and nearest-sampled otherwise, so the art stays crisp.
        const float scale = fminf((float)GetScreenWidth() / SCREEN_W,
                                  (float)GetScreenHeight() / SCREEN_H);
        const float canvasW = SCREEN_W * scale;
        const float canvasH = SCREEN_H * scale;
        const float canvasX = ((float)GetScreenWidth() - canvasW) * 0.5f;
        const float canvasY = ((float)GetScreenHeight() - canvasH) * 0.5f;

        // Mouse in canvas (overlay pixel) space, so the painted key is the
        // click target at any window size.
        Vector2 canvasMouse = { -1.0f, -1.0f };
        if (scale > 0.0f) {
            const Vector2 mouse = GetMousePosition();
            canvasMouse = { (mouse.x - canvasX)/scale, (mouse.y - canvasY)/scale };
        }
        const bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        if (clicked && CheckCollisionPointRec(canvasMouse, MENU_KEY)) {
            optionsOpen = !optionsOpen;
        }
        if (clicked && optionsOpen && CheckCollisionPointRec(canvasMouse, MENU_FULLSCREEN_ITEM)) {
            ToggleFullscreen();
        }
        const bool fullscreenHover = optionsOpen && CheckCollisionPointRec(canvasMouse, MENU_FULLSCREEN_ITEM);
        const bool keyHover = CheckCollisionPointRec(canvasMouse, MENU_KEY);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(
            viewTarget.texture,
            Rectangle{ 0.0f, 0.0f, (float)viewTarget.texture.width, -(float)viewTarget.texture.height },
            Rectangle{ canvasX + VIEW_X * scale, canvasY + VIEW_Y * scale, VIEW_W * scale, VIEW_H * scale },
            Vector2{ 0.0f, 0.0f }, 0.0f, WHITE
        );
        if (optionsOpen) {
            // Draw on the CRT glass in canvas pixels, under the overlay so the
            // monitor frame and glare stay on top of it.
            Camera2D canvasSpace = {};
            canvasSpace.offset = Vector2{ canvasX, canvasY };
            canvasSpace.zoom = scale;
            BeginMode2D(canvasSpace);
            DrawOptionsMenu(IsWindowFullscreen(), fullscreenHover);
            EndMode2D();
        }
        DrawTexturePro(
            overlay,
            Rectangle{ 0.0f, 0.0f, (float)overlay.width, (float)overlay.height },
            Rectangle{ canvasX, canvasY, canvasW, canvasH },
            Vector2{ 0.0f, 0.0f }, 0.0f, WHITE
        );
        if (keyHover) {
            DrawRectangleLinesEx(
                Rectangle{ canvasX + MENU_KEY.x * scale, canvasY + MENU_KEY.y * scale,
                           MENU_KEY.width * scale, MENU_KEY.height * scale },
                2.0f, RAYWHITE
            );
        }
        EndDrawing();
    }

    for (int i = 0; i < CEILING_COUNT; i++) {
        UnloadModel(ceilingModels[i]);
        UnloadTexture(ceilingTextures[i]);
    }
    for (int i = 0; i < PIECE_COUNT; i++) {
        UnloadModel(stonePieceModels[i]);
        UnloadTexture(stonePieceTextures[i]);
        UnloadModel(sandPieceModels[i]);
        UnloadTexture(sandPieceTextures[i]);
    }
    for (int i = 0; i < TILE_COUNT; i++) {
        UnloadModel(tileModels[i]);
        UnloadTexture(tileTextures[i]);
    }
    UnloadRenderTexture(viewTarget);
    UnloadTexture(overlay);
    CloseWindow();

    return 0;
}
