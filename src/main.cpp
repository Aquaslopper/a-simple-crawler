#include "raylib.h"

#include <cmath>

static const int MAP_W = 10;
static const int MAP_H = 10;
static const int DUNGEON_MAP[MAP_H][MAP_W] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 1, 1, 1, 0, 0, 1},
    {1, 1, 1, 0, 0, 0, 0, 0, 1, 1},
    {1, 0, 0, 0, 1, 0, 1, 1, 1, 1},
    {1, 0, 1, 1, 0, 0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 0, 0, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

static const int SCREEN_W = 1920;
static const int SCREEN_H = 1080;
static const int VIEW_X = 612;
static const int VIEW_Y = 202;
static const int VIEW_W = 698;
static const int VIEW_H = 505;

static bool IsWalkable(float x, float z) {
    int col = (int)floorf(x);
    int row = (int)floorf(z);
    if (col < 0 || col >= MAP_W || row < 0 || row >= MAP_H) return false;
    return DUNGEON_MAP[row][col] == 0;
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "a-simple-crawler");
    SetTargetFPS(60);

    Texture2D wallTex = LoadTexture("img/assets/retro-textures-fantasy/wall_brick_stone_center_depth.png");
    Texture2D floorTex = LoadTexture("img/assets/retro-textures-fantasy/floor_stone_pattern.png");
    Texture2D overlay = LoadTexture("img/overlay.png");
    RenderTexture2D viewTarget = LoadRenderTexture(VIEW_W, VIEW_H);

    Model wallModel = LoadModelFromMesh(GenMeshCube(1.0f, 1.0f, 1.0f));
    SetMaterialTexture(&wallModel.materials[0], MATERIAL_MAP_DIFFUSE, wallTex);
    Model slabModel = LoadModelFromMesh(GenMeshCube(1.0f, 0.02f, 1.0f));
    SetMaterialTexture(&slabModel.materials[0], MATERIAL_MAP_DIFFUSE, floorTex);

    Camera3D camera = {};
    camera.position = Vector3{ 5.5f, 0.5f, 5.5f };
    camera.target = Vector3{ 3.0f, 0.5f, 4.5f };
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = 50.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float yaw = -1.57079632679f; // facing -Z

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        const float moveSpeed = 1.6f;
        const float rotSpeed = 1.8f;
        const float margin = 0.2f;

        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) yaw -= rotSpeed * dt;
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) yaw += rotSpeed * dt;

        Vector3 forward = { cosf(yaw), 0.0f, sinf(yaw) };

        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
            Vector3 next = {
                camera.position.x + forward.x * moveSpeed * dt,
                camera.position.y,
                camera.position.z + forward.z * moveSpeed * dt
            };
            float mx = (forward.x > 0.0f) ? margin : -margin;
            float mz = (forward.z > 0.0f) ? margin : -margin;
            if (IsWalkable(next.x + mx, camera.position.z)) camera.position.x = next.x;
            if (IsWalkable(camera.position.x, next.z + mz)) camera.position.z = next.z;
        }

        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
            Vector3 next = {
                camera.position.x - forward.x * moveSpeed * dt,
                camera.position.y,
                camera.position.z - forward.z * moveSpeed * dt
            };
            float mx = (forward.x > 0.0f) ? -margin : margin;
            float mz = (forward.z > 0.0f) ? -margin : margin;
            if (IsWalkable(next.x + mx, camera.position.z)) camera.position.x = next.x;
            if (IsWalkable(camera.position.x, next.z + mz)) camera.position.z = next.z;
        }

        camera.target = Vector3{
            camera.position.x + forward.x,
            camera.position.y,
            camera.position.z + forward.z
        };

        BeginTextureMode(viewTarget);
        ClearBackground(BLACK);
        BeginMode3D(camera);
        for (int row = 0; row < MAP_H; row++) {
            for (int col = 0; col < MAP_W; col++) {
                float x = (float)col + 0.5f;
                float z = (float)row + 0.5f;
                if (DUNGEON_MAP[row][col] == 1) {
                    DrawModel(wallModel, Vector3{ x, 0.5f, z }, 1.0f, WHITE);
                } else {
                    DrawModel(slabModel, Vector3{ x, -0.01f, z }, 1.0f, WHITE);
                    DrawModel(slabModel, Vector3{ x, 1.01f, z }, 1.0f, WHITE);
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

    UnloadModel(slabModel);
    UnloadModel(wallModel);
    UnloadRenderTexture(viewTarget);
    UnloadTexture(overlay);
    UnloadTexture(floorTex);
    UnloadTexture(wallTex);
    CloseWindow();

    return 0;
}
