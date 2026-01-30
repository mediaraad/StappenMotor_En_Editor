#ifndef MOTION_ENGINE_H
#define MOTION_ENGINE_H

#include "motion_types.h"

#define MAX_BLOCKS 16

class MotionEngine {
public:
    MotionEngine() {}

    void begin();
    void update();

    void addBlock(MotionBlock b);
    void removeBlock(int index);
    MotionBlock* getBlock(int index);
    int getBlockCount();
    int getCurrentBlockIndex();

    float getSpeed();
    bool getDirection();

    // SPEED SCALE live aanpasbaar
    void setSpeedScale(float scale);
    float getSpeedScale();

private:
    MotionBlock blocks[MAX_BLOCKS];
    int blockCount = 0;

    int currentBlock = 0;
    unsigned long blockStartTime = 0;
    unsigned long currentBlockDuration = 0;

    float currentSpeed = 0.0f;
    bool currentDirection = true;

    float targetSpeed = 0.0f;
    bool targetDirection = true;

    float speedScale = 3.0f;

    float smooth(float current, float target, float factor);
};

#endif
