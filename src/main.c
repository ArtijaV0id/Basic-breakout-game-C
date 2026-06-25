#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "raylib.h"
#include "platform.h"
#include "blocks.h"
//#include "ball.h"

int main(){
    const size_t SCREEN_WIDTH = 500;
    const size_t SCREEN_HEIGH = 600;

    Rectangle platform = {
        .x = 280,
        .y = 500,
        .width = 100,
        .height = 30
    };

    Rectangle blocks = {
        .x = 50,
        .y = 50,
        .width = 100,
        .height = 30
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
    
    BlockGridArray(blocksArr, &blocks, 16);

    while(!WindowShouldClose()){
        DrawFPS(10,10);

        BeginDrawing();

        ClearBackground(RED);
        

        DrawPlatform(platform, GREEN);
        PlatformMove(&platform);


        DrawBall(ball_pos, ball_size, BLACK);
        BallMove(
            &ball_pos, 
            &ball_size,
            &ball_speed
        );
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
        for (int i = 0; i < 4; i++) {       // Columns
            for (int j = 0; j < 4; j++) {   // Rows
                int total_index = (j * 4) + i;


                // Calculate distinct X and Y positions for each iteration
                float block_x = blocksArr->item[total_index].x + i * (blocks.width + padding);
                float block_y = blocksArr->item[total_index].y + j * (blocks.height + padding);

                Rectangle local_block = {
                    .x = block_x,
                    .y = block_y,
                    .width = blocks.width,
                    .height = blocks.height
                };

                //blocksArr->item[total_index].x = block_x;
                //blocksArr->item[total_index].y = block_y;

                DrawBlock(
                    block_x,
                    block_y,
                    blocks.width,
                    blocks.height,
                    YELLOW
                );
                PlatformCollision(
                    &local_block, 
                    &ball_coll,
                    &ball_pos,
                    &ball_size,
                    &ball_speed
                );
            }
        }
        
        EndDrawing();
    }

    CloseWindow();

    free(blocksArr->item);
    free(blocksArr);

    return 0;
}