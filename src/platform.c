#include "raylib.h"

#include "platform.h"
#include "ball.h"

void DrawPlatform(
    Rectangle platform,
    Color color
){
    DrawRectangle(
        platform.x,
        platform.y,
        platform.width,
        platform.height,
        color
    );
}

void PlatformMove(Rectangle* platform){
    float Speed = 300;
    if( IsKeyDown(KEY_A) && platform->x > 0 ){
        platform->x -= Speed * GetFrameTime();
    }
    if(IsKeyDown(KEY_D) && (platform->x + platform->width) <= GetScreenWidth()){
        platform->x += Speed * GetFrameTime();
    }
}

void PlatformCollision(
    Rectangle* platform, 
    Rectangle* ball_coll,
    BallPos* ball_pos,
    BallSize* ball_size,
    BallSpeed* ball_speed
){
    // 1. Check if they are actually overlapping right now
    if (CheckCollisionRecs(*platform, *ball_coll)) {
        
        // Find where the ball was in the previous frame before moving inside the platform
        float prev_ball_x = ball_pos->x - ball_speed->x;
        float prev_ball_y = ball_pos->y - ball_speed->y;

        // 2. Check Vertical Collisions (Top / Bottom)
        // Was the ball completely above the platform in the last frame?
        if (prev_ball_y + ball_size->radius <= platform->y) {
            ball_pos->y = platform->y - ball_size->radius;
            ball_speed->y = -ball_speed->y;
        } 
        // Was the ball completely below the platform in the last frame?
        else if (prev_ball_y - ball_size->radius >= platform->y + platform->height) {
            ball_pos->y = platform->y + platform->height + ball_size->radius;
            ball_speed->y = -ball_speed->y;
        }
        
        // 3. Check Horizontal Collisions (Sides)
        // Was the ball completely to the left of the platform in the last frame?
        else if (prev_ball_x + ball_size->radius <= platform->x) {
            ball_pos->x = platform->x - ball_size->radius;
            ball_speed->x = -ball_speed->x;
        } 
        // Was the ball completely to the right of the platform in the last frame?
        else if (prev_ball_x - ball_size->radius >= platform->x + platform->width) {
            ball_pos->x = platform->x + platform->width + ball_size->radius;
            ball_speed->x = -ball_speed->x;
        }
    }
}