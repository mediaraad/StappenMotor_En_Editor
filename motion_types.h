#ifndef MOTION_TYPES_H
#define MOTION_TYPES_H

enum BlockType {
    CONSTANT = 0,
    ENVELOPE,
    TREMOR,
    PULSE,
    CHAOS,
    DIR_PLAY,
    PAUSE
};

struct MotionBlock {
    int type = CONSTANT;
    int minSpeed = 100;
    int maxSpeed = 500;
    int minDuration = 3; // sec
    int maxDuration = 8; // sec
    float randomness = 0.5;
    int intensity = 50;
};

#endif
