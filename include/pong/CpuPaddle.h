#pragma once
#include "Paddle.h"
#include "raylib.h"
#include "raymath.h"
#include "config.h"

class CpuPaddle: public Paddle{
public: 
    void Update(int ball_y);
    
};