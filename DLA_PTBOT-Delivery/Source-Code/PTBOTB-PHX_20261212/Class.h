#ifndef CLASS_H
#define CLASS_H

#include <Arduino.h>

extern long delayALL;
void SetFront(int speed);
void SetBack(int speed);
void BB(int speed, float timer);
void BB(int speed, float timer, char direction);
void FF(int speed, float timer);
void FF(int speed, float timer, char direction);
void spinDegree(int degree);
void SetWall();
void lift(int position);
void SetArm();


class Movements {
public:
  void FowardChunkAt40Speed(float chunkCount) {
    if (chunkCount <= 0) return;

    float initialRange = 750;
    float offsetRange = 500;  // average between +500 and +500

    FF(40, initialRange + (chunkCount - 1) * offsetRange);
  }
  void FowardChunkAt40Speed(float chunkCount, char direction) {
    if (chunkCount <= 0) return;

    float initialRange = 750;
    float offsetRange = 500;

    FF(40, initialRange + (chunkCount - 1) * offsetRange);
    if (direction == 'L' || direction == 'l'){
      spinDegree(-90);
    }
    if (direction == 'R' || direction == 'r'){
      spinDegree(90);
    }
  }
  void BackwardChunkAt40Speed(float chunkCount) {
    if (chunkCount <= 0) return;

    float initialRange = 700;
    float offsetRange = 500; // average between + 500 and + 500

    BB(40, initialRange + (chunkCount - 1) * offsetRange);
  }
  void BackwardChunkAt40Speed(float chunkCount, char direction) {
    if (chunkCount <= 0) return;

    float initialRange = 700;
    float offsetRange = 500;

    BB(40, initialRange + (chunkCount - 1) * offsetRange);
    if (direction == 'L' || direction == 'l'){
      spinDegree(-90);
    }
    if (direction == 'R' || direction == 'r'){
      spinDegree(90);
    }
  }
  void SetFront(float timer) {
    ::SetFront(25);
    delay(100);
    BB(25, timer);
    delay(delayALL);
  }

  void SetFront(float timer, char direction) {
    SetFront(timer);
    if (direction == 'L' || direction == 'l') spinDegree(-90);
    if (direction == 'R' || direction == 'r') spinDegree(90);
    delay(delayALL);
  }
  void SetFrontWall(float timer){
    SetWall();
    lift(4);
    SetFront(timer);
    lift(0);
    SetArm();
  }
  void SetFrontWall(float timer, char direction){
    SetWall();
    lift(4);
    SetFront(timer, direction);
    lift(0);
    SetArm();
  }

  void SetBack(float timer) {
    ::SetBack(25);
    delay(100);
    FF(25, timer);
    delay(delayALL);
  }

  void SetBack(float timer, char direction) {
    SetBack(timer);
    if (direction == 'L' || direction == 'l') spinDegree(-90);
    if (direction == 'R' || direction == 'r') spinDegree(90);
    delay(delayALL);
  }
};

inline Movements movements_Alya;

#endif
