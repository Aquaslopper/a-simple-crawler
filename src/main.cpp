#include "raylib.h"
#include "textures.h"
#include "levels.h"
#include "movement.h"
#include "overlay.h"

// South, east, north, west face offsets.
static const int FACE_DX[4] = {0, 1, 0, -1};
static const int FACE_DZ[4] = {1, 0, -1, 0};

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
    Texture2D decorTextures[DECOR_COUNT];
    Model decorModels[DECOR_COUNT];
    for (int i = 0; i < DECOR_COUNT; i++) {
        decorTextures[i] = LoadTexture(DECORATION_PATHS[i]);
        decorModels[i] = LoadModelFromMesh(GenMeshPlane(1.0f, 1.0f, 1, 1));
        decorModels[i].transform = wallFaceRotation;
        SetMaterialTexture(&decorModels[i].materials[0], MATERIAL_MAP_DIFFUSE, decorTextures[i]);
    }
    Texture2D overlay = LoadTexture("img/overlay.png");
    RenderTexture2D viewTarget = LoadRenderTexture(VIEW_W, VIEW_H);

    Camera3D camera = {};
    camera.position = Vector3{ 15.5f, 0.5f, 5.5f };
    camera.target = Vector3{ 15.5f, 0.5f, 4.5f };
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = 50.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Player player;
    Overlay overlayUi;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        UpdateOverlay(overlayUi, FitCanvasToWindow());
        if (!overlayUi.optionsOpen) UpdateMovement(player, camera, dt);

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
                        for (int face = 0; face < 4; face++) {
                            const int nc = col + FACE_DX[face], nr = row + FACE_DZ[face];
                            if (nc < 0 || nc >= MAP_W || nr < 0 || nr >= MAP_H ||
                                IsWallTile(DUNGEON_MAP[nr][nc])) continue;
                            const int piece = GetWallPiece(col, row, -FACE_DZ[face], FACE_DX[face]);
                            const Model wallFace = tile == TILE_WALL_STONE ?
                                stonePieceModels[piece] : sandPieceModels[piece];
                            DrawModelEx(wallFace,
                                Vector3{x + FACE_DX[face]*0.5f, 0.5f, z + FACE_DZ[face]*0.5f},
                                Vector3{0.0f, 1.0f, 0.0f}, face*90.0f,
                                Vector3{1.0f, 1.0f, 1.0f}, WHITE);
                        }
                    } else {
                        DrawModel(tileModels[tile], Vector3{x, 0.5f, z}, 1.0f, WHITE);
                    }
                    // Decorations (doors/windows) drawn over exposed wall faces.
                    const int decor = DECOR_MAP[row][col];
                    if (decor >= 0) {
                        for (int face = 0; face < 4; face++) {
                            const int nc = col + FACE_DX[face], nr = row + FACE_DZ[face];
                            if (nc < 0 || nc >= MAP_W || nr < 0 || nr >= MAP_H ||
                                IsWallTile(DUNGEON_MAP[nr][nc])) continue;
                            DrawModelEx(decorModels[decor],
                                Vector3{x + FACE_DX[face]*0.51f, 0.5f, z + FACE_DZ[face]*0.51f},
                                Vector3{0.0f, 1.0f, 0.0f}, face*90.0f,
                                Vector3{1.0f, 1.0f, 1.0f}, WHITE);
                        }
                    }
                } else {
                    DrawModel(tileModels[tile], Vector3{ x, -0.01f, z }, 1.0f, WHITE);
                    DrawModel(ceilingModels[CEILING_MAP[row][col]], Vector3{ x, 1.01f, z }, 1.0f, WHITE);
                }
            }
        }
        EndMode3D();
        EndTextureMode();

        // Recomputed after the menu may have toggled fullscreen.
        const CanvasFit canvas = FitCanvasToWindow();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(
            viewTarget.texture,
            Rectangle{ 0.0f, 0.0f, (float)viewTarget.texture.width, -(float)viewTarget.texture.height },
            Rectangle{ canvas.x + VIEW_X * canvas.scale, canvas.y + VIEW_Y * canvas.scale,
                       VIEW_W * canvas.scale, VIEW_H * canvas.scale },
            Vector2{ 0.0f, 0.0f }, 0.0f, WHITE
        );
        DrawOverlay(overlay, canvas, overlayUi);
        EndDrawing();
    }

    for (int i = 0; i < CEILING_COUNT; i++) {
        UnloadModel(ceilingModels[i]);
        UnloadTexture(ceilingTextures[i]);
    }
    for (int i = 0; i < DECOR_COUNT; i++) {
        UnloadModel(decorModels[i]);
        UnloadTexture(decorTextures[i]);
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
