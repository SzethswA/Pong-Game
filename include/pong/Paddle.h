#pragma once
#include "raylib.h"
#include "raymath.h"
#include "config.h"

class Paddle {
protected:
    // Protected members can be accessed by derived classes
    // but not by other classes or functions.
    // This is useful for encapsulation in OOP.
    void LimitMovement();

public:
    // Paddle power-up types 
    enum PowerUpType {NONE, Green, Blue, Orange}; // Power-up types for the paddle
    PowerUpType paddlePowerupType = NONE; // Current power-up type for the paddle
    float paddlePowerupTimer = 0.0f; // Timer for paddle power-up
    float paddlePowerupDuration = 10.0f; // Duration of paddle p-Up in secs.
    float defaultHeight = 120.0f; // Default width of the paddle

    float x,y; // Position of the paddle
    float width, height; // Size of the paddle
    int speed; // Speed of the paddle

    //clone members
    bool hasClone = false; // Whether the paddle has a clone
    float cloneX = 0.0f; // X position of the clone paddle
    float cloneY = 0.0f; // Y position of the clone paddle
    float cloneWidth = 0.0f; // Width of the clone paddle
    float cloneHeight = 0.0f; // Height of the clone paddle

    void Draw();
    void Update();
};