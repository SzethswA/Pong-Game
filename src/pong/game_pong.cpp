#include "raylib.h"
#include <math.h>
#include "pong/Ball.h"
#include "pong/Paddle.h"
#include "pong/CpuPaddle.h"

/*
 The purpose of this code is to create a simple Pong game using Raylib.
 The different is this code is implemented in C++ and using classes to 
 represent the ball and paddles. 
 Topics involvedin the Object-Oriented Programming (OOP) are:

 1. Classes and Objects: The code defines classes for Ball, Paddle, and CpuPaddle.

 2. Encapsulation: The properties and methods of the Ball and Paddle classes are encapsulated within the class.
        Code ex. : The Ball class has properties like x, y, speed_x, speed_y, and radius, and methods like Draw and Update.

 3. Inheritance: The CpuPaddle class inherits from the Paddle class, allowing it to use its properties and methods.
        Code ex: CpuPaddle::Update(int ball_y) method uses the Paddle's properties to update its position based on the ball's position.

 4. Polymorphism: The Draw and Update methods can be overridden in derived classes if needed.
          Code ex. CpuPaddle::Update(int ball_y) method is a specific implementation for the CPU paddle.

 5. Constructors and Destructors: The classes can have constructors to initialize their properties, although not explicitly defined here.
        Code ex. : The Ball and Paddle classes have properties initialized in the Pong function.

 This is good example of how to use classes in C++ to create a simple game structure.

 All credit goes to the youtube channel "Programming with Nick" for his tutorial 
 Link to the video: https://www.youtube.com/watch?v=VLJlTaFvHo4&ab_channel=ProgrammingWithNick

 Personal Modifications:
 - Changed the colors of the ball and paddles to different shades of blue and green.
 - Added sound effects for paddle hit, wall hit, and when a player wins.
*/
static Color Green = Color{38,185,154,255}; 
static Color Dark_Green = Color{20,160,133,255}; 
static Color Light_Green = Color{129,204,184,255}; 
static Color Yellow = Color{243,213,91,255}; 


static Color Blue = Color{0, 0, 255, 255}; // Color for the ball
static Color Dark_Blue = Color{0, 0, 139, 255}; // Darker shade of blue for the ball
static Color Light_Blue = Color{173, 216, 230, 255}; // Lighter shade of blue for the ball
static Color Orange = Color{255, 165, 0, 255}; // Color for the ball trail

int player_score = 0; // Player's score
int cpu_score = 0; // CPU's score  


class Paddle; // Forward declaration of Paddle class

Ball ball;
Paddle player;
CpuPaddle cpu;

bool handlePaddleCollision(Paddle& paddle, Ball& ball, float paddleX, float paddleY, float paddleW, float paddleH, bool isLeftSide){
    if(CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{paddleX, paddleY, paddleW, paddleH})){
        if( isLeftSide)     
            ball.x = paddleX + paddleW + ball.radius; // Pos ball just outside the paddle
        else 
            ball.x = paddleX - ball.radius; // Pos ball just outside the paddle
            
        ball.speed_x *= -1; // Reverse the ball's horizontal speed
        ball.speed_x *= 1.10f; // Increase the speed of the ball slightly
        ball.speed_y *= 1.10f; // Increase the speed of the ball slightly

        // Use green p-up if ball is green
        if(ball.powerupType == Ball::Green) {
            paddle.paddlePowerupType = Paddle::Green; // Set paddle power-up type to Green
            paddle.paddlePowerupTimer = 0.0f; // Reset paddle power-up timer
            float centerY = paddle.y + paddle.height / 2; // Center of paddle
            paddle.height = paddle.defaultHeight * 2.0f; // Double the paddle width
            paddle.y = centerY - paddle.height / 2; // Re-center paddle vertically
        }
        // Blue p-up 
        if(ball.powerupType == Ball::Blue) {
            paddle.paddlePowerupType = Paddle::Blue; // paddle p-up to blue
            paddle.paddlePowerupTimer = 0.0f; //  Reset 
            paddle.hasClone = true; // Set clone state to true
            paddle.cloneHeight = paddle.height; // Store height
            paddle.cloneWidth = paddle.width; // Store width
            //Have clones halfway between paddle and center
            if(isLeftSide)
                paddle.cloneX = SCREEN_WIDTH / 4 - paddle.width / 2; // hafway bewtween left and center
            else
                paddle.cloneX = 3 * SCREEN_WIDTH / 4 - paddle.width / 2; // hafway bewtween right and center
            paddle.cloneY = paddle.y; // Clone paddle starts at same height as player paddle
        }
        // Orange p-up
        if(ball.powerupType == Ball::Orange) {
            paddle.paddlePowerupType = Paddle::Orange; // Set paddle power up to orange
            paddle.paddlePowerupTimer = 0.0f; // Reset paddle p-up timer
        }

        // Reset powerup state and timer
        ball.powerupType = Ball::NONE;
        ball.powerupTimer = 0.0f;

        PlaySound(ball.sfx_paddle); // Play sound effect for paddle hit
        return true; // Collision detected
    }
    return false; // No collision
}
void Pong(){
    // %%% Game Structure %%%
    // === Definitions ===
    InitAudioDevice(); // Initialize audio device
    ball.sfx_paddle = LoadSound("assets/sfx/paddle.mp3"); // Load sound effect for paddle hit
    ball.sfx_wall = LoadSound("assets/sfx/wall.mp3"); // Load sound effect for wall hit
    ball.sfx_winner = LoadSound("assets/sfx/winner.mp3"); // Load sound effect for when a player wins
    //printf("Starting Game!\n"); 
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "My Pong Game!");
    SetTargetFPS(60); // Set the game to run at 60 FPS

    ball.radius = 20;
    ball.x = SCREEN_WIDTH/ 2;
    ball.y = SCREEN_HEIGHT / 2;
    ball.speed_x = DEFAULT_SPEED;
    ball.speed_y = DEFAULT_SPEED;

    // Initialize trail array to start position
    for(int i = 0; i < TRAIL_LENGTH; i++) {
        ball.trail[i] = {ball.x, ball.y}; // Set each trail pos to intit. pos of ball
    }

    player.width = 25; // Width of the paddle
    player.height = 120; // Height of the paddle
    player.x = 10; // Left side of screen
    player.y = SCREEN_HEIGHT / 2 - player.height/2; // Centered vertically
    player.speed = 10; // Speed of the paddle
    player.defaultHeight = player.height; // Store default width for power-up reset

    cpu.height = 120; // Height of the CPU paddle
    cpu.width = 25; // Width of the CPU paddle
    cpu.x = SCREEN_WIDTH - player.width - 10; // Right side of the screen
    cpu.y = SCREEN_HEIGHT / 2 - cpu.height / 2; // Centered vertically
    cpu.speed = 6; // Speed of the CPU paddle
    cpu.defaultHeight = cpu.defaultHeight; // Store default width for power-up reset

    // === Game Loop ===
    while(!WindowShouldClose()){
        // --- Event Handling ---
        if (IsKeyPressed(KEY_ESCAPE)) {
            //printf("Exiting Pong Game!\n");
            CloseWindow(); // Exit the game loop if escape key is pressed
        }

        // Toggle fullscreen with F11
        if(IsKeyPressed(KEY_F11) ||
        (
            (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)) &&
            IsKeyPressed(KEY_ENTER)
        )
        ) {
            ToggleFullscreen();
        }
        BeginDrawing();
        ClearBackground(BLACK);

        // === Update ===
        ball.Update(player, cpu);
        static float timeSinceLastPowerup = 0.0f; // Timer for power-up generation
        timeSinceLastPowerup += GetFrameTime(); // Increment timer by frame time
        static Ball::PowerUpType lastPowerupType = Ball::NONE; // Last power-up type generated

        if(ball.powerupType == Ball::NONE && timeSinceLastPowerup > 10.0f) {
            int r;
            do {
                r = GetRandomValue(1,3); // 1->Green, 2->Blue, 3->Orange 
            } while ((Ball::PowerUpType)r == lastPowerupType); // Ensure new power-up is different from the last one
            ball.powerupType = (Ball::PowerUpType)r;
            ball.powerupTimer = 0.0f;
            timeSinceLastPowerup = 0.0f; 
        }

        if(ball.powerupType != Ball::NONE) {
            ball.powerupTimer += GetFrameTime(); // Increment powerup timer
            if(ball.powerupTimer > ball.powerupDuration) {
                ball.powerupType = Ball::NONE; // Reset powerup type after duration
                ball.powerupTimer = 0.0f; // Reset timer
            }
        }

        player.Update();
        cpu.Update(ball.y); // Update CPU paddle based on ball position

        // Check for collision with paddles
        //- Main Paddles -
        handlePaddleCollision(player, ball, player.x, player.y, player. width, player.height, true); // Player paddle collision
        handlePaddleCollision(cpu, ball, cpu.x, cpu.y, cpu.width, cpu.height, false); // CPU paddle collision

        // Clone paddles
        if(player.hasClone)
            handlePaddleCollision(player, ball, player.cloneX, player.cloneY, player.cloneWidth, player.cloneHeight, true); // Player's clone paddle collision
        if(cpu.hasClone)
            handlePaddleCollision(cpu, ball, cpu.cloneX, cpu.cloneY, cpu.cloneWidth, cpu.cloneHeight, false); // CPU's clone paddle collision
        

        // === Drawing ===
        DrawLine(SCREEN_WIDTH/2,0,SCREEN_WIDTH/ 2, SCREEN_HEIGHT, WHITE); 
        DrawRectangle(SCREEN_WIDTH / 2,0, SCREEN_WIDTH / 2,SCREEN_HEIGHT, BLACK);
        DrawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 150, Light_Blue); 
        ball.Draw(player, cpu);
        cpu.Draw();
        player.Draw();
        DrawText(TextFormat("%i",cpu_score), SCREEN_WIDTH/ 4 -20, 20, 80, WHITE);
        DrawText(TextFormat("%i",player_score), 3*SCREEN_WIDTH/ 4 -20, 20, 80, WHITE);

        EndDrawing();
    }
    UnloadSound(ball.sfx_paddle); // Unload sound effect for paddle hit
    UnloadSound(ball.sfx_wall);
    CloseWindow();
}