#ifndef PLATFORM_DEFENITION
#define PLATFORM_DEFENITION

#include "raylib.h"
#include "ball.h"

void DrawPlatform(Rectangle platform, Color color);
void PlatformMove(Rectangle* platform);
void PlatformCollision(Rectangle* platform, Rectangle* ball_coll,BallPos* ball_pos,BallSize* ball_size,BallSpeed* ball_speed);

#endif