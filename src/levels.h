#pragma once

#include <array>
#include "textures.h"

static const int MAP_W = 32;
static const int MAP_H = 24;

// Symbol legend: uppercase walls, lowercase/punctuation floors
// (W = wide wood, D = dirt wall, e = dirt floor).
static constexpr int TileFromSymbol(char symbol) {
    switch (symbol) {
        case '#': return TILE_WALL_STONE;
        case 'S': return TILE_WALL_SAND;
        case 'T': return TILE_WALL_TIMBER;
        case 'R': return TILE_WALL_ROCK;
        case 'C': return TILE_WALL_SMALL_STONE;
        case 'A': return TILE_WALL_SMALL_SAND;
        case 'P': return TILE_WALL_STONE_PLAIN;
        case 'D': return TILE_WALL_GROUND_DIRT;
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
        case 'e': return TILE_FLOOR_GROUND_DIRT;
        default: return TILE_WALL_STONE; // Unknown symbols remain solid.
    }
}

static constexpr char MAP_SYMBOLS[MAP_H][MAP_W + 1] = {
    "################################",
    "###########..........###########",
    "###########..........###########",
    "###########..........###########",
    "###########..........###########",
    "###########..........###########",
    "###########..........###########",
    "###############pp###############",
    "SSSSSSSSS######pp######CCCCCCCCC",
    "SrrrrrrrS###DDDppDDD###CbbbbbbbC",
    "SrrrrrrrS###DeeeeeeD###CbbbbbbbC",
    "SrrrrrrrpppppeeeeeepppppbbbbbbbC",
    "SrrrrrrrpppppeeeeeepppppbbbbbbbC",
    "SrrrrrrrS###DeeeeeeD###CbbbbbbbC",
    "SrrrrrrrS###DeeeeeeD###CbbbbbbbC",
    "SrrrrrrrS###DeeeeeeD###CbbbbbbbC",
    "SSSSSSSSS###DDDppDDD###CCCCCCCCC",
    "##########TTTTTppTTTTT##########",
    "##########TWWWWWWWWWWT##########",
    "##########TWWWWWWWWWWT##########",
    "##########TWWWWWWWWWWT##########",
    "##########TWWWWWWWWWWT##########",
    "##########TWWWWWWWWWWT##########",
    "##########TTTTTTTTTTTT##########",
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
// 0 = grey clay, 1 = thatch, 2 = red clay.
// Entries over walls are ignored by the renderer.
static constexpr char CEILING_SYMBOLS[MAP_H][MAP_W + 1] = {
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "02222222000000000000000000000000",
    "02222222000001111110000000000000",
    "02222222000001111110000000000000",
    "02222222000001111110000000000000",
    "02222222000001111110000000000000",
    "02222222000001111110000000000000",
    "02222222000001111110000000000000",
    "00000000000000000000000000000000",
    "00000000000000000000000000000000",
    "00000000000111111111100000000000",
    "00000000000111111111100000000000",
    "00000000000111111111100000000000",
    "00000000000111111111100000000000",
    "00000000000111111111100000000000",
    "00000000000000000000000000000000",
};

static constexpr int CeilingFromSymbol(char symbol) {
    switch (symbol) {
        case '1': return CEILING_THATCH;
        case '2': return CEILING_CLAY_RED;
        case '0':
        default: return CEILING_CLAY_GREY;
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

// Decoration layer drawn over wall faces, same row/column coordinates as
// MAP_SYMBOLS. '.' = none. Symbols name their asset:
// d = door_wood, D = door_metal_gate, w = window_square_divided,
// r = window_round_divided, b = window_square_divided_boarded,
// t = window_tall_divided.
static constexpr char DECOR_SYMBOLS[MAP_H][MAP_W + 1] = {
    ".............w..w..w............",
    "................................",
    "..........w..........w..........",
    "................................",
    ".....................d..........",
    "..........w..........w..........",
    "................................",
    "............w.d..d.d............",
    "..r..r....................t.t...",
    "..............d..d..............",
    "........D...D......D...D.......t",
    "r...............................",
    "................................",
    "D.......D...D......D...D........",
    "...............................t",
    "................................",
    "..r..r........d..d........t.t...",
    "..............d..d..............",
    "................................",
    "..........b..........b..........",
    "................................",
    "................................",
    "..........b..........b..........",
    "...........d.b....b.............",
};

static constexpr int DecorationFromSymbol(char symbol) {
    switch (symbol) {
        case 'd': return DECOR_DOOR_WOOD;
        case 'D': return DECOR_DOOR_METAL_GATE;
        case 'w': return DECOR_WINDOW_SQUARE_DIVIDED;
        case 'r': return DECOR_WINDOW_ROUND_DIVIDED;
        case 'b': return DECOR_WINDOW_SQUARE_DIVIDED_BOARDED;
        case 't': return DECOR_WINDOW_TALL_DIVIDED;
        default: return -1;
    }
}

static constexpr auto DECOR_MAP = [] {
    std::array<std::array<int, MAP_W>, MAP_H> decorations{};
    for (int row = 0; row < MAP_H; row++) {
        for (int col = 0; col < MAP_W; col++) {
            decorations[row][col] = DecorationFromSymbol(DECOR_SYMBOLS[row][col]);
        }
    }
    return decorations;
}();
