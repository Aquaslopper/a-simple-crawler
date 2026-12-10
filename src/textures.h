#pragma once

// Functional texture library for a-simple-crawler.
// Categories: map tiles (floors/walls), wall corner pieces (autotiling),
// ceilings (top slabs), decorations (doors/windows drawn over walls).
// Excluded (not standalone tiles): *_trimsheet atlases, *_overlay,
// floor_ground_water* (not walkable), roof bottom/top slopes.

enum TileType {
    TILE_FLOOR_STONE = 0,
    TILE_FLOOR_WOOD = 1,
    TILE_WALL_STONE = 2,
    TILE_WALL_TIMBER = 3,
    TILE_WALL_ROCK = 4,
    TILE_WALL_SAND = 5,
    TILE_WALL_SMALL_STONE = 6,
    TILE_WALL_SMALL_SAND = 7,
    TILE_WALL_STONE_PLAIN = 8,
    TILE_FLOOR_STONE_PLAIN = 9,
    TILE_FLOOR_STONE_SMALL = 10,
    TILE_FLOOR_WOOD_WIDE = 11,
    TILE_FLOOR_TILES_BLUE = 12,
    TILE_FLOOR_TILES_SAND = 13,
    TILE_FLOOR_TILES_TAN = 14,
    TILE_FLOOR_STONE_GRATE = 15,
    TILE_FLOOR_STONE_DEPTH = 16,
    TILE_FLOOR_STONE_SMALL_DEPTH = 17,
    TILE_FLOOR_STONE_SAND_GRATE = 18,
    TILE_FLOOR_STONE_SAND_INSET = 19,
    TILE_FLOOR_STONE_SAND_RANDOM = 20,
    TILE_FLOOR_STONE_SAND_RANDOM_DEPTH = 21,
    TILE_FLOOR_TILES_BLUE_LARGE = 22,
    TILE_FLOOR_TILES_BLUE_DAMAGED = 23,
    TILE_FLOOR_TILES_SAND_LARGE = 24,
    TILE_FLOOR_TILES_SAND_DAMAGED = 25,
    TILE_FLOOR_TILES_TAN_LARGE = 26,
    TILE_FLOOR_TILES_TAN_DAMAGED = 27,
    TILE_FLOOR_WOOD_DAMAGED = 28,
    TILE_FLOOR_WOOD_DEPTH = 29,
    TILE_FLOOR_WOOD_WIDE_DAMAGED = 30,
    TILE_FLOOR_WOOD_WIDE_DEPTH = 31,
    TILE_FLOOR_GROUND_DIRT = 32,
    TILE_FLOOR_GROUND_GRASS = 33,
    TILE_FLOOR_GROUND_SAND = 34,
    TILE_FLOOR_CUSTOM = 35,
    TILE_WALL_SAND_BANNER = 36,
    TILE_WALL_SAND_DEPTH = 37,
    TILE_WALL_STONE_CENTER = 38,
    TILE_WALL_STONE_BANNER = 39,
    TILE_WALL_SMALL_SAND_DEPTH = 40,
    TILE_WALL_SMALL_STONE_DEPTH = 41,
    TILE_WALL_ROCK_STRUCTURE = 42,
    TILE_WALL_STONE_DEPTH = 43,
    TILE_WALL_TIMBER_STRUCTURE = 44,
    TILE_WALL_TIMBER_CROSS = 45,
    TILE_WALL_TIMBER_DIAGONAL = 46,
    TILE_WALL_TIMBER_HORIZONTAL = 47,
    TILE_WALL_TIMBER_VERTICAL = 48,
    TILE_WALL_TIMBER_CLAY = 49,
    TILE_WALL_TIMBER_CLAY_DIAGONAL = 50,
    TILE_WALL_TIMBER_FRAME = 51,
    TILE_WALL_TIMBER_FRAME_DIAGONAL = 52,
    TILE_WALL_TIMBER_PLANKS = 53,
    TILE_WALL_TIMBER_PLANKS_BOARDED = 54,
    TILE_WALL_TIMBER_PLANKS_CROSS = 55,
    TILE_WALL_TIMBER_PLANKS_DIAGONAL = 56,
    TILE_WALL_CUSTOM = 57,
    TILE_COUNT = 58
};

static const char* TILE_TEXTURE_PATHS[TILE_COUNT] = {
    "img/assets/retro-textures-fantasy/floor_stone_pattern.png",
    "img/assets/retro-textures-fantasy/floor_wood_planks.png",
    "img/assets/retro-textures-fantasy/wall_brick_stone_center_depth.png",
    "img/assets/retro-textures-fantasy/wall_timber.png",
    "img/assets/retro-textures-fantasy/wall_rock.png",
    "img/assets/retro-textures-fantasy/wall_brick_sand_center.png",
    "img/assets/retro-textures-fantasy/wall_brick_small_stone.png",
    "img/assets/retro-textures-fantasy/wall_brick_small_sand.png",
    "img/assets/retro-textures-fantasy/wall_stone.png",
    "img/assets/retro-textures-fantasy/floor_stone.png",
    "img/assets/retro-textures-fantasy/floor_stone_pattern_small.png",
    "img/assets/retro-textures-fantasy/floor_wood_planks_wide.png",
    "img/assets/retro-textures-fantasy/floor_tiles_blue_small.png",
    "img/assets/retro-textures-fantasy/floor_tiles_sand_small.png",
    "img/assets/retro-textures-fantasy/floor_tiles_tan_small.png",
    "img/assets/retro-textures-fantasy/floor_stone_grate.png",
    "img/assets/retro-textures-fantasy/floor_stone_pattern_depth.png",
    "img/assets/retro-textures-fantasy/floor_stone_pattern_small_depth.png",
    "img/assets/retro-textures-fantasy/floor_stone_sand_grate.png",
    "img/assets/retro-textures-fantasy/floor_stone_sand_inset.png",
    "img/assets/retro-textures-fantasy/floor_stone_sand_random.png",
    "img/assets/retro-textures-fantasy/floor_stone_sand_random_depth.png",
    "img/assets/retro-textures-fantasy/floor_tiles_blue_large.png",
    "img/assets/retro-textures-fantasy/floor_tiles_blue_small_damaged.png",
    "img/assets/retro-textures-fantasy/floor_tiles_sand_large.png",
    "img/assets/retro-textures-fantasy/floor_tiles_sand_small_damaged.png",
    "img/assets/retro-textures-fantasy/floor_tiles_tan_large.png",
    "img/assets/retro-textures-fantasy/floor_tiles_tan_small_damaged.png",
    "img/assets/retro-textures-fantasy/floor_wood_planks_damaged.png",
    "img/assets/retro-textures-fantasy/floor_wood_planks_depth.png",
    "img/assets/retro-textures-fantasy/floor_wood_planks_wide_damaged.png",
    "img/assets/retro-textures-fantasy/floor_wood_planks_wide_depth.png",
    "img/assets/retro-textures-fantasy/floor_ground_dirt.png",
    "img/assets/retro-textures-fantasy/floor_ground_grass.png",
    "img/assets/retro-textures-fantasy/floor_ground_sand.png",
    "img/assets/Floor_tile.png",
    "img/assets/retro-textures-fantasy/wall_brick_sand_center_banner.png",
    "img/assets/retro-textures-fantasy/wall_brick_sand_center_depth.png",
    "img/assets/retro-textures-fantasy/wall_brick_stone_center.png",
    "img/assets/retro-textures-fantasy/wall_brick_stone_center_banner.png",
    "img/assets/retro-textures-fantasy/wall_brick_small_sand_depth.png",
    "img/assets/retro-textures-fantasy/wall_brick_small_stone_depth.png",
    "img/assets/retro-textures-fantasy/wall_rock_structure.png",
    "img/assets/retro-textures-fantasy/wall_stone_depth.png",
    "img/assets/retro-textures-fantasy/wall_timber_structure.png",
    "img/assets/retro-textures-fantasy/wall_timber_structure_cross.png",
    "img/assets/retro-textures-fantasy/wall_timber_structure_diagonal.png",
    "img/assets/retro-textures-fantasy/wall_timber_structure_horizontal.png",
    "img/assets/retro-textures-fantasy/wall_timber_structure_vertical.png",
    "img/assets/retro-textures-fantasy/timber_square_clay.png",
    "img/assets/retro-textures-fantasy/timber_square_clay_diagonal.png",
    "img/assets/retro-textures-fantasy/timber_square_frame.png",
    "img/assets/retro-textures-fantasy/timber_square_frame_diagonal.png",
    "img/assets/retro-textures-fantasy/timber_square_planks.png",
    "img/assets/retro-textures-fantasy/timber_square_planks_boarded.png",
    "img/assets/retro-textures-fantasy/timber_square_planks_cross.png",
    "img/assets/retro-textures-fantasy/timber_square_planks_diagonal.png",
    "img/assets/wall_tile.png",
};

enum WallPiece {
    PIECE_CENTER = 0,
    PIECE_LEFT = 1,
    PIECE_RIGHT = 2,
    PIECE_BOTH = 3,
    PIECE_COUNT = 4
};

static const char* WALL_STONE_PIECES[PIECE_COUNT] = {
    "img/assets/retro-textures-fantasy/wall_brick_stone_center_depth.png",
    "img/assets/retro-textures-fantasy/wall_brick_stone_left.png",
    "img/assets/retro-textures-fantasy/wall_brick_stone_right.png",
    "img/assets/retro-textures-fantasy/wall_brick_stone_both.png",
};

static const char* WALL_SAND_PIECES[PIECE_COUNT] = {
    "img/assets/retro-textures-fantasy/wall_brick_sand_center.png",
    "img/assets/retro-textures-fantasy/wall_brick_sand_left.png",
    "img/assets/retro-textures-fantasy/wall_brick_sand_right.png",
    "img/assets/retro-textures-fantasy/wall_brick_sand_both.png",
};

enum CeilingType {
    CEILING_CUSTOM = 0,
    CEILING_THATCH = 1,
    CEILING_CLAY_GREY = 2,
    CEILING_CLAY_RED = 3,
    CEILING_COUNT = 4
};

static const char* CEILING_PATHS[CEILING_COUNT] = {
    "img/assets/Celine_tile.png",
    "img/assets/retro-textures-fantasy/roof_thatch_center.png",
    "img/assets/retro-textures-fantasy/roof_clay_grey_center.png",
    "img/assets/retro-textures-fantasy/roof_clay_red_center.png",
};

enum DecorationType {
    DECOR_DOOR_METAL_FRAME = 0,
    DECOR_DOOR_METAL_GATE = 1,
    DECOR_DOOR_METAL_GATE_LOCK = 2,
    DECOR_DOOR_WOOD = 3,
    DECOR_DOOR_WOOD_FRAME = 4,
    DECOR_DOOR_WOOD_HANDLE = 5,
    DECOR_DOOR_WOOD_WINDOW = 6,
    DECOR_DOOR_WOOD_WINDOW_LIT = 7,
    DECOR_WINDOW_ROUND_DIVIDED = 8,
    DECOR_WINDOW_ROUND_DIVIDED_BOARDED = 9,
    DECOR_WINDOW_ROUND_DIVIDED_LIT = 10,
    DECOR_WINDOW_ROUND_PANE = 11,
    DECOR_WINDOW_ROUND_PANE_BOARDED = 12,
    DECOR_WINDOW_ROUND_PANE_LIT = 13,
    DECOR_WINDOW_SQUARE_CLOSED = 14,
    DECOR_WINDOW_SQUARE_DIVIDED = 15,
    DECOR_WINDOW_SQUARE_DIVIDED_BOARDED = 16,
    DECOR_WINDOW_SQUARE_DIVIDED_LIT = 17,
    DECOR_WINDOW_SQUARE_FRAME = 18,
    DECOR_WINDOW_SQUARE_HORIZONTAL = 19,
    DECOR_WINDOW_SQUARE_HORIZONTAL_BOARDED = 20,
    DECOR_WINDOW_SQUARE_HORIZONTAL_LIT = 21,
    DECOR_WINDOW_SQUARE_METAL = 22,
    DECOR_WINDOW_SQUARE_METAL_FORTIFIED = 23,
    DECOR_WINDOW_SQUARE_PANE = 24,
    DECOR_WINDOW_SQUARE_PANE_BOARDED = 25,
    DECOR_WINDOW_SQUARE_PANE_LIT = 26,
    DECOR_WINDOW_SQUARE_VERTICAL = 27,
    DECOR_WINDOW_SQUARE_VERTICAL_BOARDED = 28,
    DECOR_WINDOW_SQUARE_VERTICAL_LIT = 29,
    DECOR_WINDOW_TALL_DIVIDED = 30,
    DECOR_WINDOW_TALL_DIVIDED_DAMAGED = 31,
    DECOR_WINDOW_TALL_DIVIDED_LIT = 32,
    DECOR_WINDOW_TALL_PANE = 33,
    DECOR_WINDOW_TALL_PANE_LIT = 34,
    DECOR_WINDOW_TALL_ROUNDED = 35,
    DECOR_WINDOW_TALL_ROUNDED_DAMAGED = 36,
    DECOR_WINDOW_TALL_ROUNDED_LIT = 37,
    DECOR_WINDOW_TALL_VERTICAL = 38,
    DECOR_WINDOW_TALL_VERTICAL_LIT = 39,
    DECOR_COUNT = 40
};

static const char* DECORATION_PATHS[DECOR_COUNT] = {
    "img/assets/retro-textures-fantasy/door_metal_frame.png",
    "img/assets/retro-textures-fantasy/door_metal_gate.png",
    "img/assets/retro-textures-fantasy/door_metal_gate_lock.png",
    "img/assets/retro-textures-fantasy/door_wood.png",
    "img/assets/retro-textures-fantasy/door_wood_frame.png",
    "img/assets/retro-textures-fantasy/door_wood_handle.png",
    "img/assets/retro-textures-fantasy/door_wood_window.png",
    "img/assets/retro-textures-fantasy/door_wood_window_lit.png",
    "img/assets/retro-textures-fantasy/window_round_divided.png",
    "img/assets/retro-textures-fantasy/window_round_divided_boarded.png",
    "img/assets/retro-textures-fantasy/window_round_divided_lit.png",
    "img/assets/retro-textures-fantasy/window_round_pane.png",
    "img/assets/retro-textures-fantasy/window_round_pane_boarded.png",
    "img/assets/retro-textures-fantasy/window_round_pane_lit.png",
    "img/assets/retro-textures-fantasy/window_square_closed.png",
    "img/assets/retro-textures-fantasy/window_square_divided.png",
    "img/assets/retro-textures-fantasy/window_square_divided_boarded.png",
    "img/assets/retro-textures-fantasy/window_square_divided_lit.png",
    "img/assets/retro-textures-fantasy/window_square_frame.png",
    "img/assets/retro-textures-fantasy/window_square_horizontal.png",
    "img/assets/retro-textures-fantasy/window_square_horizontal_boarded.png",
    "img/assets/retro-textures-fantasy/window_square_horizontal_lit.png",
    "img/assets/retro-textures-fantasy/window_square_metal.png",
    "img/assets/retro-textures-fantasy/window_square_metal_fortified.png",
    "img/assets/retro-textures-fantasy/window_square_pane.png",
    "img/assets/retro-textures-fantasy/window_square_pane_boarded.png",
    "img/assets/retro-textures-fantasy/window_square_pane_lit.png",
    "img/assets/retro-textures-fantasy/window_square_vertical.png",
    "img/assets/retro-textures-fantasy/window_square_vertical_boarded.png",
    "img/assets/retro-textures-fantasy/window_square_vertical_lit.png",
    "img/assets/retro-textures-fantasy/window_tall_divided.png",
    "img/assets/retro-textures-fantasy/window_tall_divided_damaged.png",
    "img/assets/retro-textures-fantasy/window_tall_divided_lit.png",
    "img/assets/retro-textures-fantasy/window_tall_pane.png",
    "img/assets/retro-textures-fantasy/window_tall_pane_lit.png",
    "img/assets/retro-textures-fantasy/window_tall_rounded.png",
    "img/assets/retro-textures-fantasy/window_tall_rounded_damaged.png",
    "img/assets/retro-textures-fantasy/window_tall_rounded_lit.png",
    "img/assets/retro-textures-fantasy/window_tall_vertical.png",
    "img/assets/retro-textures-fantasy/window_tall_vertical_lit.png",
};

static bool IsWallTile(int tile) {
    return tile == TILE_WALL_STONE || tile == TILE_WALL_TIMBER || tile == TILE_WALL_ROCK ||
           tile == TILE_WALL_SAND || tile == TILE_WALL_SMALL_STONE || tile == TILE_WALL_SMALL_SAND ||
           tile == TILE_WALL_STONE_PLAIN || tile == TILE_WALL_SAND_BANNER || tile == TILE_WALL_SAND_DEPTH ||
           tile == TILE_WALL_STONE_CENTER || tile == TILE_WALL_STONE_BANNER || tile == TILE_WALL_SMALL_SAND_DEPTH ||
           tile == TILE_WALL_SMALL_STONE_DEPTH || tile == TILE_WALL_ROCK_STRUCTURE || tile == TILE_WALL_STONE_DEPTH ||
           tile == TILE_WALL_TIMBER_STRUCTURE || tile == TILE_WALL_TIMBER_CROSS || tile == TILE_WALL_TIMBER_DIAGONAL ||
           tile == TILE_WALL_TIMBER_HORIZONTAL || tile == TILE_WALL_TIMBER_VERTICAL || tile == TILE_WALL_TIMBER_CLAY ||
           tile == TILE_WALL_TIMBER_CLAY_DIAGONAL || tile == TILE_WALL_TIMBER_FRAME ||
           tile == TILE_WALL_TIMBER_FRAME_DIAGONAL || tile == TILE_WALL_TIMBER_PLANKS ||
           tile == TILE_WALL_TIMBER_PLANKS_BOARDED || tile == TILE_WALL_TIMBER_PLANKS_CROSS ||
           tile == TILE_WALL_TIMBER_PLANKS_DIAGONAL || tile == TILE_WALL_CUSTOM;
}

static bool IsFloorTile(int tile) {
    return tile == TILE_FLOOR_STONE || tile == TILE_FLOOR_WOOD || tile == TILE_FLOOR_STONE_PLAIN ||
           tile == TILE_FLOOR_STONE_SMALL || tile == TILE_FLOOR_WOOD_WIDE || tile == TILE_FLOOR_TILES_BLUE ||
           tile == TILE_FLOOR_TILES_SAND || tile == TILE_FLOOR_TILES_TAN || tile == TILE_FLOOR_STONE_GRATE ||
           tile == TILE_FLOOR_STONE_DEPTH || tile == TILE_FLOOR_STONE_SMALL_DEPTH || tile == TILE_FLOOR_STONE_SAND_GRATE ||
           tile == TILE_FLOOR_STONE_SAND_INSET || tile == TILE_FLOOR_STONE_SAND_RANDOM ||
           tile == TILE_FLOOR_STONE_SAND_RANDOM_DEPTH || tile == TILE_FLOOR_TILES_BLUE_LARGE ||
           tile == TILE_FLOOR_TILES_BLUE_DAMAGED || tile == TILE_FLOOR_TILES_SAND_LARGE ||
           tile == TILE_FLOOR_TILES_SAND_DAMAGED || tile == TILE_FLOOR_TILES_TAN_LARGE ||
           tile == TILE_FLOOR_TILES_TAN_DAMAGED || tile == TILE_FLOOR_WOOD_DAMAGED || tile == TILE_FLOOR_WOOD_DEPTH ||
           tile == TILE_FLOOR_WOOD_WIDE_DAMAGED || tile == TILE_FLOOR_WOOD_WIDE_DEPTH || tile == TILE_FLOOR_GROUND_DIRT ||
           tile == TILE_FLOOR_GROUND_GRASS || tile == TILE_FLOOR_GROUND_SAND || tile == TILE_FLOOR_CUSTOM;
}

static bool HasWallPieces(int tile) {
    return tile == TILE_WALL_STONE || tile == TILE_WALL_SAND;
}
