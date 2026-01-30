#include "motion_engine.h"
#include <Arduino.h>

void MotionEngine::begin() {
    currentBlock = 0;
    blockStartTime = millis();
    currentSpeed = 0.0f;
    currentDirection = true;
    currentBlockDuration = 0;
}

void MotionEngine::addBlock(MotionBlock b) {
    if(blockCount < MAX_BLOCKS) {
        blocks[blockCount++] = b;
    }
}

void MotionEngine::removeBlock(int index) {
    if(index < 0 || index >= blockCount) return;
    for(int i = index; i < blockCount - 1; i++) blocks[i] = blocks[i+1];
    blockCount--;
    if(currentBlock >= blockCount) currentBlock = 0;
}

MotionBlock* MotionEngine::getBlock(int index) {
    if(index < 0 || index >= blockCount) return nullptr;
    return &blocks[index];
}

int MotionEngine::getBlockCount() { return blockCount; }
int MotionEngine::getCurrentBlockIndex() { return currentBlock; }

void MotionEngine::update() {
    if(blockCount == 0) return;

    unsigned long now = millis();
    MotionBlock* b = getBlock(currentBlock);
    if(!b) return;

    if(currentBlockDuration <= 0) {
        currentBlockDuration = random(b->minDuration * 1000, b->maxDuration * 1000 + 1);
        blockStartTime = now;
    }

    float targetMinSpeed = b->minSpeed * speedScale;
    float targetMaxSpeed = b->maxSpeed * speedScale;

    targetSpeed = targetMinSpeed + (targetMaxSpeed - targetMinSpeed) * ((float)random(0,1000)/1000.0);
    targetDirection = random(0,1000) < 500 ? true : false;

    currentSpeed = smooth(currentSpeed, targetSpeed, 0.05);
    currentDirection = targetDirection;

    if(now - blockStartTime >= currentBlockDuration) {
        currentBlock++;
        if(currentBlock >= blockCount) currentBlock = 0;
        currentBlockDuration = 0;
    }
}

float MotionEngine::getSpeed() {
    float stepsPerSec = currentSpeed;
    if(stepsPerSec < 1.0f) stepsPerSec = 1.0f;
    return stepsPerSec;
}

bool MotionEngine::getDirection() { return currentDirection; }

float MotionEngine::smooth(float current, float target, float factor) {
    return current + (target - current) * factor;
}

void MotionEngine::setSpeedScale(float scale) { speedScale = scale; }
float MotionEngine::getSpeedScale() { return speedScale; }
