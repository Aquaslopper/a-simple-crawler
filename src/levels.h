#pragma once

#include <array>
#include "textures.h"

static const int MAP_W = 10;
static const int MAP_H = 10;

// Symbol legend: uppercase walls, lowercase/punctuation floors (W = wide wood).
static constexpr int TileFromSymbol(char symbol) {
    switch (symbol) {
        case '#': return TILE_WALL_STONE;
        case 'S': return TILE_WALL_SAND;
        case 'T': return TILE_WALL_TIMBER;
        case 'R': return TILE_WALL_ROCK;
        case 'C': return TILE_WALL_SMALL_STONE;
        case 'A': return TILE_WALL_SMALL_SAND;
        case 'P': return TILE_WALL_STONE_PLAIN;
        case '.': return TILE_FLOOR_STONE;
        case 'w': return TILE_FLOOR_WOOD;
        case 'W': return TILE_FLOOR_WOOD_WIDE;
        case 'b': return TILE_FLOOR_TILES_BLUE;
        case 's': return TILE_FLOOR_TILES_SAND;
        case 't': return TILE_FLOOR_TILES_TAN;
        case 'p': return TILE_FLOOR_STONE_PLAIN;
        case 'c': return TILE_FLOOR_STONE_SMALL;
        case 'r': return TILE_FLOOR_STONE_SAND_RANDOM;
        case 'g': return TILE_FLOOR_STONE_GRATE;
        case 'd': return TILE_FLOOR_WOOD_DAMAGED;
        case 'x': return TILE_FLOOR_TILES_TAN_DAMAGED;
        default: return TILE_WALL_STONE; // Unknown symbols remain solid.
    }
}

static constexpr char MAP_SYMBOLS[MAP_H][MAP_W + 1] = {
    "##########",
    "#.w.SSTbs#",
    "#.SSSWRtp#",
    "###c...t##",
    "#ww.C.AP.#",
    "#.TT..Tbs#",
    "#........#",
    "####S.####",
    "#rgd..x..#",
    "##########",
};

// Decode once at compile time; rendering and movement keep using tile IDs.
static constexpr auto DUNGEON_MAP = [] {
    std::array<std::array<int, MAP_W>, MAP_H> tiles{};
    for (int row = 0; row < MAP_H; row++) {
        for (int col = 0; col < MAP_W; col++) {
            tiles[row][col] = TileFromSymbol(MAP_SYMBOLS[row][col]);
        }
    }
    return tiles;
}();

// Ceiling layer uses the same row/column coordinates as MAP_SYMBOLS.
// 0 = custom, 1 = thatch, 2 = grey clay, 3 = red clay.
// Entries over walls are ignored by the renderer.
static constexpr char CEILING_SYMBOLS[MAP_H][MAP_W + 1] = {
    "0000000000",
    "0000111220",
    "0000111220",
    "0000000220",
    "0110000220",
    "0110000330",
    "0000000330",
    "0000000000",
    "0111003330",
    "0000000000",
};

static constexpr int CeilingFromSymbol(char symbol) {
    switch (symbol) {
        case '1': return CEILING_THATCH;
        case '2': return CEILING_CLAY_GREY;
        case '3': return CEILING_CLAY_RED;
        case '0':
        default: return CEILING_CUSTOM;
    }
}

static constexpr auto CEILING_MAP = [] {
    std::array<std::array<int, MAP_W>, MAP_H> ceilings{};
    for (int row = 0; row < MAP_H; row++) {
        for (int col = 0; col < MAP_W; col++) {
            ceilings[row][col] = CeilingFromSymbol(CEILING_SYMBOLS[row][col]);
        }
    }
    return ceilings;
}();
