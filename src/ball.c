#include <stdbool.h>

#include "ball.h"
#include "raylib.h"


void DrawBall(
    BallPos *ball_pos,
    BallSize *ball_size,
    Color color
){
    DrawCircle(ball_pos->x, ball_pos->y, ball_size->radius, color);
}

void BallMove(
    BallPos* ball_pos,
    BallSize* ball_size,
    BallSpeed* ball_speed
){

    ball_pos->x += ball_speed->x * GetFrameTime();
    ball_pos->y += ball_speed->y * GetFrameTime();
    
    //TODO: ANALIZE THIS CODE
    //TODO: ADD collision to platform :/
    if(ball_pos->x <= ball_size->radius){
        ball_pos->x = ball_size->radius;
        ball_speed->x = ball_speed->x * -1;
    } else if(ball_pos->x >= (GetScreenWidth() - ball_size->radius)){
        ball_pos->x = GetScreenWidth() - ball_size->radius;
        ball_speed->x = ball_speed->x * -1;
    }
    //RLAPI bool CheckCollisionRecs(Rectangle rec1, Rectangle rec2); 

    // In BallMove: remove the bottom screen bounce
    if(ball_pos->y <= ball_size->radius){
        ball_pos->y = ball_size->radius;
        ball_speed->y = ball_speed->y * -1;
    }
}

void BallCollisionMove(Rectangle* ball_coll, BallPos* ball_pos){
    ball_coll->x = ball_pos->x - (ball_coll->width / 2);
    ball_coll->y = ball_pos->y - (ball_coll->height / 2);
}

// Pass pointers so state persists across frames
void BallDestroy(
    BallPos* ball_pos,
    BallSpeed* ball_speed,
    BallSize* ball_size,
    Rectangle platform,
    bool* ball_is_alive,
    unsigned short* lives
){
    if(*ball_is_alive == true){
        DrawBall(ball_pos, ball_size, BLACK);
        BallMove(ball_pos, ball_size, ball_speed);

        if((ball_pos->y - ball_size->radius) > GetScreenHeight()){
            *ball_is_alive = false;
            (*lives)--;
        }
    } else {
        if(*lives > 0){
            DrawText("Press SPACE to start!", GetScreenWidth() / 2, GetScreenHeight() / 2, 12, YELLOW);

            if(IsKeyPressed(KEY_SPACE)){
                ball_pos->x = platform.x + (platform.width / 2);
                ball_pos->y = platform.y - 30;

                ball_speed->x = 100;
                ball_speed->y = -100;
                *ball_is_alive = true;
            }
        } else {
            DrawText("GAME OVER!", GetScreenWidth() / 2, GetScreenHeight() / 2, 12, YELLOW);
        }
    }
}
