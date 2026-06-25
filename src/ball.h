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

void DrawBall(
    BallPos ball_pos,
    BallSize ball_size,
    Color color
){
    DrawCircle(ball_pos.x, ball_pos.y, ball_size.radius, color);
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

    if(ball_pos->y <= ball_size->radius){
        ball_pos->y = ball_size->radius;
        ball_speed->y = ball_speed->y * -1;
    } else if(ball_pos->y >= (GetScreenHeight() - ball_size->radius)){
        ball_pos->y = GetScreenHeight() - ball_size->radius;
        ball_speed->y = ball_speed->y * -1;
    }
}

void BallCollisionMove(Rectangle* ball_coll, BallPos* ball_pos){
    ball_coll->x = ball_pos->x - (ball_coll->width / 2);
    ball_coll->y = ball_pos->y - (ball_coll->height / 2);
}