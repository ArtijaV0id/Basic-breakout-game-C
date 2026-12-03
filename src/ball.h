#ifndef BALL_DEFENITION
#define BALL_DEFENITION

#include "raylib.h"

typedef struct {
    float radius;
} BallSize;

typedef struct{
    float x;
    float y;
} BallSpeed;

typedef struct{
    float x;
    float y;
} BallPos;

void DrawBall(BallPos *ball_pos, BallSize *ball_size, Color color);
void BallMove(BallPos* ball_pos, BallSize* ball_size, BallSpeed* ball_speed);
void BallCollisionMove(Rectangle* ball_coll, BallPos* ball_pos);
void BallDestroy(BallPos* ball_pos, BallSpeed* ball_speed, BallSize* ball_size, Rectangle platform, bool* ball_is_alive, unsigned short* lives);

#endif