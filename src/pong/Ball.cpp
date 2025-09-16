#include "pong/Ball.h" 
#include "pong/Paddle.h"

extern int cpu_score; // CPU's score
extern int player_score; // Player's score

void Ball::Draw(const Paddle& player, const Paddle& cpu) {
    bool orangeActive = (player.paddlePowerupType == Paddle::Orange || cpu.paddlePowerupType == Paddle::Orange); // Check if orange power-up is active)
    float orangeTimer = 0.0f; // Timer for orange power-up

    // find largerst timer for both paddle could have orange
    if(player.paddlePowerupType == Paddle::Orange) 
        orangeTimer = player.paddlePowerupTimer; // Get player's orange timer
    if(cpu.paddlePowerupType == Paddle::Orange && cpu.paddlePowerupTimer > orangeTimer)
        orangeTimer = cpu.paddlePowerupTimer; // Get CPU's orange timer if it's larger

    bool blink = false; // Var to control blinking
    if(orangeActive){
        float duration = player.paddlePowerupDuration; // Duration of the power-up
        if( orangeTimer > duration - 1.0f) {
            blink = (fmod(orangeTimer, 0.3f) < 0.15f);;
        }
    }
    if(!blink){
        Color mainColor = RAYWHITE;
        if (powerupType == Green) mainColor = GREEN;
        else if (powerupType == Blue) mainColor = BLUE;
        else if (powerupType == Orange) mainColor = ORANGE;
        for(int i = 0; i < TRAIL_LENGTH; i++){
            int index = (trailIndex + i) %  TRAIL_LENGTH; // Calculate the index for the trail
            float t = (float)i / TRAIL_LENGTH; // Normalize the index to a value between 0 and 1
            float trailRadius = radius * (0.5f + 0.5f * t);
            Color trailColor = Fade(mainColor, 0.3 * t); // Fade the color
            DrawCircleV(trail[index], radius, trailColor); // Draw the trail circle 
        }
        DrawCircle(x,y,radius, mainColor);
    }
}

void Ball::Update(const Paddle &player, const Paddle &cpu)
{
    x += speed_x;
    y += speed_y;
    if(player.paddlePowerupType == Paddle::Orange || cpu.paddlePowerupType == Paddle::Orange) {
        wavePhase += 0.35f; // Increment wavePhase
        y += sinf(wavePhase) * 18.0f; // Oscillate the ball's y position
    }
        
    // Check for collision with the walls
    if ( y + radius >= GetScreenHeight()|| y - radius <= 0){ // If the ball hits the top or bottom wall
        speed_y *= -1; // Reverse the vertical speed
        PlaySound(sfx_wall); // Play sound effect for wall hit
    } 
        
    if ( x + radius >= GetScreenWidth()){ // Cpu wins
        cpu_score++; // Increment CPU score
        ResetBall(-1); // Reset the ball position 
        PlaySound(sfx_winner); // Play sound effect for when a player wins
    } 
    if(x - radius <= 0){ 
        player_score++; // Increment player score
        ResetBall(1); // Reset the ball position
       PlaySound(sfx_winner); // Play sound effect for when a player wins
    }

    trail[trailIndex] = {x,y};
    trailIndex = (trailIndex + 1) % TRAIL_LENGTH; // Update the trail index to create a circular trail effect
}

void Ball::ResetBall(int direction){
    x = GetScreenWidth() / 2; // Reset ball to center of screen
    y = GetScreenHeight() / 2; // Reset ball to center of screen

    int speed_choices[2] = {-1,1}; // Possible speeds for the ball
    speed_x = DEFAULT_SPEED * direction; 
    speed_y = DEFAULT_SPEED * speed_choices[GetRandomValue(0,1)]; // Randomly choose a speed direction
}
