#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdbool.h>

#include "raylib.h"
#include "platform.h"
#include "blocks.h"
#include "ball.h"

int main(){
    const size_t SCREEN_WIDTH = 500;
    const size_t SCREEN_HEIGH = 600;

    Rectangle platform = {
        .x = 280,
        .y = 500,
        .width = 100,
        .height = 30
    };

    Block blocks = {
        .x = 50,
        .y = 50,
        .width = 100,
        .height = 30,
        .active = true,
    };

    BallSize ball_size = {.radius = 20};
    BallPos ball_pos = {
        .x = 200,
        .y = 400
    };
    BallSpeed ball_speed = {
        .x = 100.0f,
        .y = 100.0f
    };

    Rectangle ball_coll = {
        .x = ball_pos.x,
        .y = ball_pos.y,
        .width = 30,
        .height = 30
    };

    SetTargetFPS(60);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGH, "BREAKOUT GAME");

    BlocksArr* blocksArr = (BlocksArr*)malloc(sizeof(BlocksArr));
    blocksArr->item = NULL;
    blocksArr->count = 0;
    blocksArr->size = 0;
    
    bool ball_is_alive = true;
    unsigned short lives = 3;


    BlockGridArray(blocksArr, &blocks, 16);

    while(!WindowShouldClose()){
        DrawFPS(10,10);

        BeginDrawing();

        ClearBackground(RED);
        

        DrawPlatform(platform, GREEN);
        PlatformMove(&platform);


        BallDestroy(&ball_pos, &ball_speed, &ball_size, platform, &ball_is_alive, &lives);
        //DrawPlatform(ball_coll, GREEN);
        //printf("%f\n", ball_coll.x); // FOr position debugging or hitbox :)`
        BallCollisionMove(&ball_coll, &ball_pos);
        PlatformCollision(
            &platform, 
            &ball_coll,
            &ball_pos,
            &ball_size,
            &ball_speed
        );
        
        // TODO: Draw blocks by updateing its position by x and y
        // Define the gap you want between each block
        int padding = 10; 

        //TODO: Change thos loop to draw platforms individually
        
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                int total_index = (j * 4) + i;

                // 1. Skip blocks that are already destroyed
                if (!blocksArr->item[total_index].active) {
                    continue;
                }

                float block_x = blocksArr->item[total_index].x + i * (blocks.width + padding);
                float block_y = blocksArr->item[total_index].y + j * (blocks.height + padding);

                Rectangle local_block = {
                    .x = block_x,
                    .y = block_y,
                    .width = blocks.width,
                    .height = blocks.height
                };

                // 2. Check collision before drawing
                if (CheckCollisionRecs(local_block, ball_coll)) {
                    blocksArr->item[total_index].active = false; // Destroy block
                    ball_speed.y *= -1;                          // Bounce ball
                    continue;                                    // Don't draw it this frame
                }

                // 3. Draw only surviving blocks
                DrawBlock(block_x, block_y, blocks.width, blocks.height, YELLOW);
            }
        }

        
        EndDrawing();
    }

    CloseWindow();

    free(blocksArr->item);
    free(blocksArr);

    return 0;
}