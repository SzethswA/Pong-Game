#pragma once
// Forward declare Paddle instead of including Paddle.h to avoid circular dependency
class Paddle;

#include "raylib.h"
#include "raymath.h"
#include "config.h"

class Ball {
public: 
    float x, y;  
    int speed_x, speed_y;
    int radius;
    Sound sfx_paddle; // Sound effect for paddle hit
    Sound sfx_wall; // Sound effect for wall hit
    Sound sfx_winner;   // Sound effect for when a player wins

    // -- Trail members -- 
    Vector2 trail[TRAIL_LENGTH] ={}; // Array to store the trail of the ball
    int trailIndex = 0; // Index for the trail array

    // PowerUp members
    enum PowerUpType {NONE, Green,Blue,Orange};
    PowerUpType powerupType = NONE; // Current power-up type
    float powerupTimer = 0.0f; // How long ball stays in powerup mode
    float powerupDuration = 10.0f; // Duration of the power-up in secs.
    float wavePhase = 0.0f; // Phase for wave effect in the ball trail

    void Draw(const Paddle& player, const Paddle& cpu);
    void Update(const Paddle& player, const Paddle& cpu);
    void ResetBall(int direction );
};