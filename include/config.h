#ifndef CONFIG_H
#define CONFIG_H

//#define SCREEN_WIDTH 800
//#define SCREEN_HEIGHT 450

//#define SCREEN_WIDTH 1920
//#define SCREEN_HEIGHT 1080

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 800
#define TRAIL_LENGTH 20
extern const float BALL_RADIUS; // Radius of the ball
const int DEFAULT_SPEED = 10; // Speed of the ball
#ifdef __cplusplus
extern "C" {
#endif

void Pong(void);

#ifdef __cplusplus
}
#endif

#endif // CONFIG_H