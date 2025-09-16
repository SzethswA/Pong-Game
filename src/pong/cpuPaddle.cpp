#include "pong/CpuPaddle.h"

void CpuPaddle::Update(int ball_y){
        if( y + height / 2 > ball_y ){
            y -= speed; // Move up 
        } 
        if( y + height / 2 <= ball_y){
            y += speed; // Move down
        }
        LimitMovement(); // Call the function to limit paddle movement

        // Add update powerup to cpu
        Paddle::Update(); // Call the base class Update method to handle power-up logic
        if(hasClone) {
            cloneY = y; // Clone paddle follows the main paddle's vertical position
        }
    }