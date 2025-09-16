#include "pong/Paddle.h"

void Paddle::LimitMovement(){ 
    // Function to limit paddle movement
    if( y <= 0 ) {
            y = 0; // Prevent paddle from going above the screen
        }
    if( y + height>= GetScreenHeight() ) {
        y = GetScreenHeight() - height; // Prevent paddle from going below the screen
    }
}

void Paddle::Draw(){
    Color drawColor = RAYWHITE; // Or whatever your default is

    // Blinking effect: last 1 second of powerup
    bool blink = false;
    if (paddlePowerupType != NONE && paddlePowerupTimer > paddlePowerupDuration - 1.0f) {
        // Blink: toggle every 0.15 seconds
        blink = (fmod(paddlePowerupTimer, 0.3f) < 0.15f);
    }

    if (!blink) {
        DrawRectangleRounded(Rectangle{x,y,width,height}, 0.8f, 0, WHITE); // Draw paddle with rounded corners
        // Draw clone if needed
        if (hasClone)
            
            DrawRectangleRounded(Rectangle{cloneX,cloneY,cloneWidth,cloneHeight}, 0.8f, 0, Fade(BLUE,0.5f));
    }
    // If blink==true, skip drawing (invisible for this frame)
}

void Paddle::Update(){
    {
        if( IsKeyDown(KEY_UP ) || IsKeyDown(KEY_W) ){
            y -= speed; // Move up
        }
        if( IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S) ){
            y += speed; // Move down
        }
        LimitMovement(); // Call the function to limit paddle movement

        // Powerup timer logic
        if(paddlePowerupType != NONE) {
            paddlePowerupTimer += GetFrameTime(); // Increment p-Up timer
            if(paddlePowerupTimer > paddlePowerupDuration) {
                //Powerup ends, reset width and state
                float centerY = y + height / 2; // Center of paddle
                height = defaultHeight; // Reset paddle width
                y = centerY - height / 2; // Re-center paddle vertically
                paddlePowerupType = NONE; // Reset power-up type 
                paddlePowerupTimer = 0.0f; // Reset timer

                //--Disable clone paddle when powerup ends
                hasClone = false;
            }
        }
        if(hasClone) {
            cloneY = y; // Clone paddle follows the main paddle's vertical position
        }
    }
}