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

static bool IsWallNeighbor(int col, int row) {
    if (col < 0 || col >= MAP_W || row < 0 || row >= MAP_H) return false;
    return IsWallTile(DUNGEON_MAP[row][col]);
}

static int GetWallPiece(int col, int row) {
    bool n = IsWallNeighbor(col, row - 1);
    bool s = IsWallNeighbor(col, row + 1);
    bool e = IsWallNeighbor(col + 1, row);
    bool w = IsWallNeighbor(col - 1, row);
    if ((e && w) || (n && s)) return PIECE_BOTH;
    if (e || n) return PIECE_LEFT;
    if (w || s) return PIECE_RIGHT;
    return PIECE_CENTER;
}

int main() {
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
    Texture2D stonePieceTextures[PIECE_COUNT];
    Model stonePieceModels[PIECE_COUNT];
    Texture2D sandPieceTextures[PIECE_COUNT];
    Model sandPieceModels[PIECE_COUNT];
    for (int i = 0; i < PIECE_COUNT; i++) {
        stonePieceTextures[i] = LoadTexture(WALL_STONE_PIECES[i]);
        stonePieceModels[i] = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));
        SetMaterialTexture(&stonePieceModels[i].materials[0], MATERIAL_MAP_DIFFUSE, stonePieceTextures[i]);
        sandPieceTextures[i] = LoadTexture(WALL_SAND_PIECES[i]);
        sandPieceModels[i] = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));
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

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        UpdateMovement(player, camera, dt);

        BeginTextureMode(viewTarget);
        ClearBackground(BLACK);
        BeginMode3D(camera);
        for (int row = 0; row < MAP_H; row++) {
            for (int col = 0; col < MAP_W; col++) {
                float x = (float)col + 0.5f;
                float z = (float)row + 0.5f;
                int tile = DUNGEON_MAP[row][col];
                if (IsWallTile(tile)) {
                    Model wallModel = tileModels[tile];
                    if (tile == TILE_WALL_STONE) wallModel = stonePieceModels[GetWallPiece(col, row)];
                    else if (tile == TILE_WALL_SAND) wallModel = sandPieceModels[GetWallPiece(col, row)];
                    DrawModel(wallModel, Vector3{ x, 0.5f, z }, 1.0f, WHITE);
                } else {
                    DrawModel(tileModels[tile], Vector3{ x, -0.01f, z }, 1.0f, WHITE);
                    DrawModel(ceilingModels[CEILING_MAP[row][col]], Vector3{ x, 1.01f, z }, 1.0f, WHITE);
                }
            }
        }
        EndMode3D();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTextureRec(
            viewTarget.texture,
            Rectangle{ 0.0f, 0.0f, (float)viewTarget.texture.width, -(float)viewTarget.texture.height },
            Vector2{ (float)VIEW_X, (float)VIEW_Y },
            WHITE
        );
        DrawTexture(overlay, 0, 0, WHITE);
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
