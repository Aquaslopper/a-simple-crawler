#include "raylib.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace {
constexpr int kWindowWidth = 1920;
constexpr int kWindowHeight = 1080;
constexpr int kMapWidth = 12;
constexpr int kMapHeight = 12;
constexpr int kRayCount = 280;
constexpr int kMaxRaySteps = 32;
constexpr float kFieldOfView = 1.04719755f;
constexpr float kMovementSpeed = 2.4f;
constexpr float kTurnSpeed = 1.8f;
constexpr std::array<const char*, kMapHeight> kMap = {
    "############",
    "#..........#",
    "#..##......#",
    "#..........#",
    "#.....#....#",
    "#..........#",
    "#..#....##.#",
    "#..........#",
    "#......#...#",
    "#..........#",
    "#..........#",
    "############",
};

struct Player {
    float x = 2.5f;
    float y = 2.5f;
    float angle = 0.0f;
};

const Rectangle kView = {612.0f, 202.0f, 698.0f, 505.0f};

bool IsWall(int x, int y) {
    if (x < 0 || x >= kMapWidth || y < 0 || y >= kMapHeight) {
        return true;
    }
    return kMap[static_cast<std::size_t>(y)][x] == '#';
}

void MovePlayer(Player& player, float deltaTime) {
    const float turn = static_cast<float>(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) -
                       static_cast<float>(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT));
    player.angle += turn * kTurnSpeed * deltaTime;

    const float forward = static_cast<float>(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) -
                          static_cast<float>(IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN));
    const float distance = forward * kMovementSpeed * deltaTime;
    const float nextX = player.x + std::cos(player.angle) * distance;
    const float nextY = player.y + std::sin(player.angle) * distance;

    if (!IsWall(static_cast<int>(nextX), static_cast<int>(player.y))) {
        player.x = nextX;
    }
    if (!IsWall(static_cast<int>(player.x), static_cast<int>(nextY))) {
        player.y = nextY;
    }
}

Color WallTint(float distance, bool hitXSide) {
    const float brightness = std::clamp(1.0f - distance / 12.0f, 0.25f, 1.0f);
    const float sideScale = hitXSide ? 0.78f : 1.0f;
    const auto channel = [brightness, sideScale](unsigned char value) {
        return static_cast<unsigned char>(value * brightness * sideScale);
    };
    return {channel(255), channel(255), channel(255), 255};
}

void DrawRaycastView(const Player& player, Texture2D wallTexture) {
    const float horizon = kView.y + kView.height * 0.5f;
    DrawRectangleRec(kView, {16, 10, 12, 255});
    DrawRectangle(static_cast<int>(kView.x), static_cast<int>(horizon),
                  static_cast<int>(kView.width),
                  static_cast<int>(kView.height * 0.5f), {54, 31, 22, 255});

    const float rayWidth = kView.width / static_cast<float>(kRayCount);
    for (int column = 0; column < kRayCount; ++column) {
        const float cameraOffset =
            (static_cast<float>(column) + 0.5f) / static_cast<float>(kRayCount) - 0.5f;
        const float rayAngle = player.angle + cameraOffset * kFieldOfView;
        const float rayX = std::cos(rayAngle);
        const float rayY = std::sin(rayAngle);
        int cellX = static_cast<int>(player.x);
        int cellY = static_cast<int>(player.y);
        const float deltaX = std::abs(1.0f / (std::abs(rayX) < 0.0001f ? 0.0001f : rayX));
        const float deltaY = std::abs(1.0f / (std::abs(rayY) < 0.0001f ? 0.0001f : rayY));
        const int stepX = rayX < 0.0f ? -1 : 1;
        const int stepY = rayY < 0.0f ? -1 : 1;
        float sideDistanceX = rayX < 0.0f ? (player.x - cellX) * deltaX
                                          : (cellX + 1.0f - player.x) * deltaX;
        float sideDistanceY = rayY < 0.0f ? (player.y - cellY) * deltaY
                                          : (cellY + 1.0f - player.y) * deltaY;
        bool hitXSide = false;
        bool hitWall = false;
        int steps = 0;

        while (!hitWall && steps < kMaxRaySteps) {
            if (sideDistanceX < sideDistanceY) {
                sideDistanceX += deltaX;
                cellX += stepX;
                hitXSide = true;
            } else {
                sideDistanceY += deltaY;
                cellY += stepY;
                hitXSide = false;
            }
            hitWall = IsWall(cellX, cellY);
            ++steps;
        }

        if (!hitWall) {
            continue;
        }

        const float rawDistance = hitXSide ? sideDistanceX - deltaX : sideDistanceY - deltaY;
        const float distance = std::max(0.12f, rawDistance * std::cos(rayAngle - player.angle));
        const float wallHeight = std::min(kView.height, kView.height / distance);
        const float wallTop = horizon - wallHeight * 0.5f;
        const float wallCoordinate = hitXSide ? player.y + rawDistance * rayY
                                              : player.x + rawDistance * rayX;
        const float fractionalWallCoordinate = wallCoordinate - std::floor(wallCoordinate);
        int textureX = static_cast<int>(fractionalWallCoordinate * wallTexture.width);
        textureX = std::clamp(textureX, 0, wallTexture.width - 1);
        if ((hitXSide && rayX > 0.0f) || (!hitXSide && rayY < 0.0f)) {
            textureX = wallTexture.width - textureX - 1;
        }

        const Rectangle source = {static_cast<float>(textureX), 0.0f, 1.0f,
                                  static_cast<float>(wallTexture.height)};
        const Rectangle destination = {kView.x + column * rayWidth, wallTop, rayWidth + 1.0f,
                                       wallHeight};
        DrawTexturePro(wallTexture, source, destination, {0.0f, 0.0f}, 0.0f,
                       WallTint(distance, hitXSide));
    }
}

void DrawDungeonMap(const Player& player, Texture2D tilemap) {
    constexpr float cellSize = 16.0f;
    constexpr int kFloorTileGid = 49;
    constexpr int kWallTileGid = 47;
    const float mapWidth = cellSize * kMapWidth;
    const float mapX = kView.x + kView.width - mapWidth - 40.0f;
    const float mapY = kView.y + 40.0f;
    DrawRectangle(static_cast<int>(mapX - 6.0f), static_cast<int>(mapY - 6.0f),
                  static_cast<int>(mapWidth + 12.0f),
                  static_cast<int>(cellSize * kMapHeight + 12.0f), {12, 10, 13, 190});

    for (int y = 0; y < kMapHeight; ++y) {
        for (int x = 0; x < kMapWidth; ++x) {
            const int tileGid = IsWall(x, y) ? kWallTileGid : kFloorTileGid;
            const int tileId = tileGid - 1;
            const Rectangle source = {
                static_cast<float>((tileId % 12) * 17),
                static_cast<float>((tileId / 12) * 17),
                16.0f,
                16.0f,
            };
            const Rectangle destination = {mapX + x * cellSize, mapY + y * cellSize,
                                           cellSize, cellSize};
            DrawTexturePro(tilemap, source, destination, {0.0f, 0.0f}, 0.0f, WHITE);
        }
    }

    const Vector2 playerPosition = {mapX + player.x * cellSize, mapY + player.y * cellSize};
    const Vector2 facing = {playerPosition.x + std::cos(player.angle) * 7.0f,
                            playerPosition.y + std::sin(player.angle) * 7.0f};
    DrawCircleV(playerPosition, 2.5f, {255, 203, 115, 255});
    DrawLineEx(playerPosition, facing, 1.5f, {255, 203, 115, 255});
}
}  // namespace

int main() {
    const std::string assetRoot = std::string(PROJECT_ROOT) + "/img/assets/";
    const std::string overlayPath = std::string(PROJECT_ROOT) + "/img/overlay.png";
    InitWindow(kWindowWidth, kWindowHeight, "A Simple Crawler");
    if (!IsWindowReady()) {
        return 1;
    }
    SetTargetFPS(60);

    const Texture2D overlay = LoadTexture(overlayPath.c_str());
    const Texture2D wallTexture = LoadTexture((assetRoot + "wall_tile.png").c_str());
    const Texture2D dungeonTiles = LoadTexture((assetRoot + "tiny-dungeon/tilemap.png").c_str());
    if (overlay.id == 0 || wallTexture.id == 0 || dungeonTiles.id == 0) {
        if (overlay.id != 0) UnloadTexture(overlay);
        if (wallTexture.id != 0) UnloadTexture(wallTexture);
        if (dungeonTiles.id != 0) UnloadTexture(dungeonTiles);
        CloseWindow();
        return 1;
    }

    Player player;
    while (!WindowShouldClose()) {
        const float deltaTime = std::min(GetFrameTime(), 0.05f);
        MovePlayer(player, deltaTime);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawRaycastView(player, wallTexture);
        DrawDungeonMap(player, dungeonTiles);
        DrawTexture(overlay, 0, 0, WHITE);
        EndDrawing();
    }

    UnloadTexture(dungeonTiles);
    UnloadTexture(wallTexture);
    UnloadTexture(overlay);
    CloseWindow();
    return 0;
}
