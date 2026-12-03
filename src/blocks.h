#ifndef BLOCKS_DEFENITION
#define BLOCKS_DEFENITION
#include <stdio.h>

#include "raylib.h"

// TODO: Add dynamic array of blocks
// Needed for individual blocks behaviour
typedef struct {
    Rectangle* item;
    size_t count;
    size_t size;
} BlocksArr;

void BlockGridArray(BlocksArr* block_arr, Rectangle* block, size_t size);
void DrawBlock(int block_posX, int block_posY, int block_width, int block_height, Color color);

#endif