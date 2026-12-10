#pragma once

#include "raylib.h"
#include "levels.h"

#include <cmath>

static const float STEP_TIME = 0.2f;
static const float TURN_TIME = 0.2f;
static const float REPEAT_DELAY = 0.35f;
static const float ENEMY_TIME = 0.1f;

static const int STATE_IDLE = 0;
static const int STATE_STEP = 1;
static const int STATE_TURN = 2;
static const int STATE_ENEMY = 3;

static const int ACTION_FORWARD = 0;
static const int ACTION_BACK = 1;
static const int ACTION_STRAFE_LEFT = 2;
static const int ACTION_STRAFE_RIGHT = 3;
static const int ACTION_TURN_LEFT = 4;
static const int ACTION_TURN_RIGHT = 5;

struct Player {
    int col = 15;
    int row = 5;
    float yaw = -1.57079632679f;
    float fromX = 15.5f;
    float fromZ = 5.5f;
    float toX = 15.5f;
    float toZ = 5.5f;
    float fromYaw = -1.57079632679f;
    float toYaw = -1.57079632679f;
    float animT = 0.0f;
    int state = STATE_IDLE;
    float holdT = 0.0f;
    int heldAction = -1;
};

static bool IsWalkableTile(int col, int row) {
    if (col < 0 || col >= MAP_W || row < 0 || row >= MAP_H) return false;
    return IsFloorTile(DUNGEON_MAP[row][col]);
}

static int GetHeldAction() {
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) return ACTION_FORWARD;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) return ACTION_BACK;
    if (IsKeyDown(KEY_Q)) return ACTION_STRAFE_LEFT;
    if (IsKeyDown(KEY_E)) return ACTION_STRAFE_RIGHT;
    if (IsKeyDown(KEY_LEFT)) return ACTION_TURN_LEFT;
    if (IsKeyDown(KEY_RIGHT)) return ACTION_TURN_RIGHT;
    return -1;
}

static void TryStartAction(Player &player, int action) {
    const float quarter = 1.57079632679f;
    if (action == ACTION_TURN_LEFT || action == ACTION_TURN_RIGHT) {
        player.fromYaw = player.yaw;
        player.toYaw = player.yaw + ((action == ACTION_TURN_LEFT) ? -quarter : quarter);
        player.animT = 0.0f;
        player.state = STATE_TURN;
        return;
    }

    int fx = (int)lroundf(cosf(player.yaw));
    int fz = (int)lroundf(sinf(player.yaw));
    int dCol = 0;
    int dRow = 0;
    if (action == ACTION_FORWARD) {
        dCol = fx;
        dRow = fz;
    } else if (action == ACTION_BACK) {
        dCol = -fx;
        dRow = -fz;
    } else if (action == ACTION_STRAFE_LEFT) {
        dCol = fz;
        dRow = -fx;
    } else if (action == ACTION_STRAFE_RIGHT) {
        dCol = -fz;
        dRow = fx;
    } else {
        return;
    }

    int newCol = player.col + dCol;
    int newRow = player.row + dRow;
    if (!IsWalkableTile(newCol, newRow)) return;

    player.col = newCol;
    player.row = newRow;
    player.fromX = (float)(newCol - dCol) + 0.5f;
    player.fromZ = (float)(newRow - dRow) + 0.5f;
    player.toX = (float)newCol + 0.5f;
    player.toZ = (float)newRow + 0.5f;
    player.animT = 0.0f;
    player.state = STATE_STEP;
}

static void UpdateMovement(Player &player, Camera3D &camera, float dt) {
    if (player.state == STATE_STEP) {
        player.animT += dt;
        float t = player.animT / STEP_TIME;
        if (t > 1.0f) t = 1.0f;
        camera.position.x = player.fromX + (player.toX - player.fromX) * t;
        camera.position.z = player.fromZ + (player.toZ - player.fromZ) * t;
        if (player.animT >= STEP_TIME) {
            player.state = STATE_ENEMY;
            player.animT = 0.0f;
        }
    } else if (player.state == STATE_TURN) {
        player.animT += dt;
        float t = player.animT / TURN_TIME;
        if (t > 1.0f) t = 1.0f;
        player.yaw = player.fromYaw + (player.toYaw - player.fromYaw) * t;
        camera.position.x = (float)player.col + 0.5f;
        camera.position.z = (float)player.row + 0.5f;
        if (player.animT >= TURN_TIME) {
            player.yaw = player.toYaw;
            player.state = STATE_IDLE;
        }
    } else if (player.state == STATE_ENEMY) {
        player.animT += dt;
        camera.position.x = (float)player.col + 0.5f;
        camera.position.z = (float)player.row + 0.5f;
        if (player.animT >= ENEMY_TIME) {
            player.state = STATE_IDLE;
            player.animT = 0.0f;
        }
    } else {
        camera.position.x = (float)player.col + 0.5f;
        camera.position.z = (float)player.row + 0.5f;
        int action = GetHeldAction();
        if (action == -1) {
            player.heldAction = -1;
            player.holdT = 0.0f;
        } else if (action != player.heldAction) {
            player.heldAction = action;
            player.holdT = 0.0f;
            TryStartAction(player, action);
        } else {
            player.holdT += dt;
            if (player.holdT >= REPEAT_DELAY) {
                player.holdT = 0.0f;
                TryStartAction(player, action);
            }
        }
    }

    camera.position.y = 0.5f;
    Vector3 forward = { cosf(player.yaw), 0.0f, sinf(player.yaw) };
    camera.target = Vector3{
        camera.position.x + forward.x,
        camera.position.y,
        camera.position.z + forward.z
    };
}
