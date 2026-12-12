// class SetClass {
//   public:
//     void Front(float timer){
//       SetFront(25);
//       delay(10);
//       BB(25,timer);
//       delay(delayALL);
//     }
//     void Front(float timer, char direction){
//       Front(timer);
//       if (direction == 'L' || direction == 'l'){
//         spinDegree(-90);
//       }
//       if (direction == 'R' || direction == 'r'){
//         spinDegree(90);
//       }
//       delay(delayALL);
//     }
//     void Back(float timer){
//       SetBack(25);
//       delay(10);
//       FF(25,timer);
//       delay(delayALL);
//     }
//     void Back(float timer, char direction){
//       Back(timer);
//       if (direction == 'L' || direction == 'l'){
//         spinDegree(-90);
//       }
//       if (direction == 'R' || direction == 'r'){
//         spinDegree(90);
//       }
//       delay(delayALL);
//     }
// };


// SetClass set_Alya;

void FowardChunkAt40Speed(float chunkCount) {
  Movements.FowardChunkAt40Speed(chunkCount);
}
void FowardChunkAt40Speed(float chunkCount, char direction) {
  Movements.FowardChunkAt40Speed(chunkCount,direction);
}
void BackwardChunkAt40Speed(float chunkCount) {
  Movements.BackwardChunkAt40Speed(chunkCount);
}
void BackwardChunkAt40Speed(float chunkCount, char direction) {
  Movements.BackwardChunkAt40Speed(chunkCount, direction);
}
void sf(float timer) {
  SetFront(25);
  delay(100);
  BB(25, timer);
  delay(delayALL);
}

void sf(float timer, char direction) {
  sf(timer);
  if (direction == 'L' || direction == 'l') spinDegree(-90);
  if (direction == 'R' || direction == 'r') spinDegree(90);
  delay(delayALL);
}
void sfw(float timer) {
  SetWall();
  lift(4);
  sf(timer);
  lift(0);
  SetArm();
}
void sfw(float timer, char direction) {
  SetWall();
  lift(4);
  sf(timer, direction);
  lift(0);
  SetArm();
}

void sb(float timer) {
  SetBack(25);
  delay(100);
  FF(25, timer);
  delay(delayALL);
}

void sb(float timer, char direction) {
  sb(timer);
  if (direction == 'L' || direction == 'l') spinDegree(-90);
  if (direction == 'R' || direction == 'r') spinDegree(90);
  delay(delayALL);
}

void stabilizeArm() {
  swing_current_degree[0] = Swing_Left - 23;
  swing_current_degree[1] = Swing_Right - 23;

  servoWrite(chanal_Swing_Left, swing_current_degree[0]);
  servoWrite(chanal_Swing_Right, swing_current_degree[1]);
}
void tightenGripper() {
  for (int i = Open_Left; i <= Close_Left + 30; i++) {
    servoWrite(chanal_Gripper_Left, i);
    delay(2);
  }
  for (int i = Open_Right; i <= Close_Right + 30; i++) {
    servoWrite(chanal_Gripper_Right, i);
    delay(2);
  }
}
// servoWrite(chanal_Gripper_Left, Close_Left + 30);
// servoWrite(chanal_Gripper_Right, Close_Right + 30);

void PickCan(int pick_height) {  // ระยะแท่น 5 10 15
  servoWrite(chanal_Swing_Left, Swing_Left - 3);
  servoWrite(chanal_Swing_Right, Swing_Right - 3);
  servoWrite(chanal_Gripper_Left, Open_Left);
  servoWrite(chanal_Gripper_Right, Open_Right);
  lift(pick_height);
  if (pick_height != 0) moveToCan(pick_can_distance);  //float pick_can_distance = 7.5;  // ค่าระยะจอดหน้าแท่นหยิบ
  else moveToCan0(can_distance);
  delay(100);
  servoCloseLeft();
  servoCloseRight();
  delay(200);
  lift(pick_height + 3);  // ยกเผื่อไว้อีก 1 cm
  delay(300);
}
void set_clos_open() {
  STOP();
  servoCloseLeft();
  STOP();
  servoCloseRight();
  STOP();
  servoOpenLeft();
  STOP();
  servoOpenRight();
}
void get_b(int lif) {  // จับกระป๋อง (ยก lif)
  servoCloseLeft();
  servoCloseRight();
  lift(lif);
}
void drop_b(int open) {                                // กางแขน คู่
  servoWrite(chanal_Gripper_Left, Close_Left - open);  //S2 หุบมือ ชุดมือจับมือซ้ายค่าน้อยยิ่งอ้า เลย -
  servoWrite(chanal_Gripper_Right, Close_Right - open);
  delay(1000);
  servoOpenLeft();
  servoOpenRight();
}

void setCan1(int open) {
  lift(0);
  delay(150);
  // servoWrite(chanal_Gripper_Left, Open_Left);
  // servoWrite(chanal_Gripper_Right, Open_Right);
  servoWrite(chanal_Gripper_Left, Close_Left - open);  //S2 หุบมือ ชุดมือจับมือซ้ายค่าน้อยยิ่งอ้า เลย -
  servoWrite(chanal_Gripper_Right, Close_Right - open);
  delay(1000);
  FF(10);
  delay(200);
  motorStop();
  lift(0);
  servoWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Gripper_Right, Close_Right);
  delay(150);
  lift(3);
  delay(150);
}
void setCanRehydrated(int open) {
  lift(0);
  delay(150);
  // servoWrite(chanal_Gripper_Left, Open_Left);
  // servoWrite(chanal_Gripper_Right, Open_Right);
  for (int i = Close_Left; i >= Close_Left - open; i--) {
    servoWrite(chanal_Gripper_Left, i);
    delay(1);
  }
  for (int i = Close_Right; i >= Close_Right - open; i--) {
    servoWrite(chanal_Gripper_Right, i);
    delay(1);
  }

  // servoWrite(chanal_Gripper_Left, Close_Left - open); //S2 หุบมือ ชุดมือจับมือซ้ายค่าน้อยยิ่งอ้า เลย -
  // servoWrite(chanal_Gripper_Right, Close_Right - open);
  delay(1000);
  FF(10);
  delay(200);
  motorStop();
  lift(0);
  servoWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Gripper_Right, Close_Right);
  delay(150);
  lift(3);
  delay(150);
}

void set_close_open() {
  STOP();
  servoCloseLeft();
  STOP();
  servoOpenLeft();
  STOP();
  servoCloseRight();
  STOP();
  servoOpenRight();
}
void releaseCan(char gripperSide) {
  if (gripperSide == 'L' || gripperSide == 'l') {
    for (int i = Close_Left; i >= Open_Left - 10; i--) {
      servoWrite(chanal_Gripper_Left, i);
      delay(6.5);
    }
    delay(delayALL);
  } else if (gripperSide == 'R' || gripperSide == 'r') {
    for (int i = Close_Right; i >= Open_Right - 10; i--) {
      servoWrite(chanal_Gripper_Right, i);
      delay(6.5);
    }
    delay(delayALL);
  } else if (gripperSide == 'A' || gripperSide == 'a') {
    for (int i = Close_Left; i >= Open_Left - 10; i--) {
      servoWrite(chanal_Gripper_Left, i);
      delay(3.5);
    }
    for (int i = Close_Right; i >= Open_Right - 10; i--) {
      servoWrite(chanal_Gripper_Right, i);
      delay(3.5);
    }
    delay(delayALL);
  }
}
void pickCanRehydrated(int pick_height, bool switch_lr) {
  bool useTimer = 1;
  servoWrite(chanal_Gripper_Left, Open_Left - 15);
  servoWrite(chanal_Gripper_Right, Open_Right - 15);
  SetArm();
  lift(pick_height);
  if (pick_height != 0) moveToCan(SonarDis);
  else if (pick_height == 0 && useTimer) {
    moveToCanTime(2700);
  } else moveToCan0(CanZeroDistance);
  if (pick_height != 0) { lift(pick_height - 2); }
  motorStop();
  delay(500);
  // servoCloseLeft();
  // servoCloseRight();
  servoWrite(chanal_Gripper_Left, Close_Left + 30);
  servoWrite(chanal_Gripper_Right, Close_Right + 30);
  // tightenGripper();
  delay(500);
  lift(pick_height + 2);
  delay(150);
  if (switch_lr == 1) {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    swingGripper('l', Swing_Left - (switch_degree + 13));
    delay(200);
    servoWrite(chanal_Gripper_Left, Open_Left);
    delay(200);
    swingGripper('l', Swing_Left - switch_degree);
    delay(300);
    BB(30, 400);
    switchGripper('r', 'l');
    delay(1200);
    servoWrite(chanal_Gripper_Right, Open_Right);
    swingGripper('r', Swing_Right - (switch_degree + 10));
    lift(pick_height + 4);
    moveToCan(SonarDis);
    lift(pick_height + 2);
    delay(400);
    servoCloseRight();
    delay(200);
    vTaskSuspend(switchGripperTaskHandle);
  }
  delay(200);
  // if (pick_height != 0){
  //   lift(pick_height + 4);
  // }
  BB(30, 500);
  lift(3);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);

  // setCan1(30);
  setCanRehydrated(30);

  BB(30, 525);
}
void pickCanRehydratedOffSet(int pick_height, bool switch_lr, float offset) {
  bool useTimer = 1;
  servoWrite(chanal_Gripper_Left, Open_Left - 15);
  servoWrite(chanal_Gripper_Right, Open_Right - 15);
  SetArm();
  lift(pick_height);
  if (pick_height != 0) moveToCan(SonarDis);
  else if (pick_height == 0 && useTimer) {
    moveToCanTime(2700);
  } else moveToCan0(CanZeroDistance);
  if (pick_height != 0) { lift(pick_height - 2); }
  motorStop();
  delay(500);
  // servoCloseLeft();
  // servoCloseRight();
  servoWrite(chanal_Gripper_Left, Close_Left + 30);
  servoWrite(chanal_Gripper_Right, Close_Right + 30);
  // tightenGripper();
  delay(150);
  lift(pick_height + 2);
  delay(150);
  if (switch_lr == 1) {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    swingGripper('l', Swing_Left - (switch_degree + 13));
    delay(200);
    servoWrite(chanal_Gripper_Left, Open_Left);
    delay(200);
    swingGripper('l', Swing_Left - switch_degree);
    delay(300);
    BB(30, 400);
    switchGripper('r', 'l');
    delay(1200);
    servoWrite(chanal_Gripper_Right, Open_Right);
    swingGripper('r', Swing_Right - (switch_degree + 10));
    lift(pick_height + 4);
    moveToCan(SonarDis);
    lift(pick_height + 2);
    delay(400);
    servoCloseRight();
    delay(200);
    vTaskSuspend(switchGripperTaskHandle);
  }
  // if (pick_height != 0){
  //   lift(pick_height + 4);
  // }
  BB(30, 500);
  lift(3);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);

  // setCan1(30);
  setCanRehydrated(30);

  BB(30, 525 + offset);
}

void placeCan1Rehydrated(int drop_height, int distance, char from_gripper, char drop_point) {
  bool switch_can = 0;
  servoWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Gripper_Right, Close_Right);
  if (drop_height != 15) {
    lift(drop_height + 3);
  } else {
    lift(drop_height + 5);
  }
  if (from_gripper == 'l' && drop_point == 'l') {
    swingGripper('l', Swing_Left + switch_degree - 20);
    swingGripper('r', Swing_Right + 90);
  } else if (from_gripper == 'l' && drop_point == 'c') {
    swingGripper('l', Swing_Left - (switch_degree + 10));
    swingGripper('r', Swing_Right + 90);
  } else if (from_gripper == 'r' && drop_point == 'r') {
    swingGripper('l', Swing_Left + 90);
    swingGripper('r', Swing_Right + switch_degree - 20);  //-10
  } else if (from_gripper == 'r' && drop_point == 'c') {
    swingGripper('l', Swing_Left + 90);
    swingGripper('r', Swing_Right - (switch_degree + 10));  //+10
  } else {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    switchGripper(from_gripper, drop_point);
    switch_can = 1;
  }
  moveToCan(distance);
  // FF(10, MoveTimerPlace);
  motorStop();
  lift(drop_height + 0.3);
  delay(300);
  if (switch_can == 0) dropCan(from_gripper, drop_height);
  else dropCan(drop_point, drop_height);
  delay(200);
  BB(30, 500);
  lift(3);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);
  // setupServo();
  vTaskSuspend(switchGripperTaskHandle);
  BB(30, 575);  // some section may need + 300 offset
}
void placeCan1_J(int drop_height, char from_gripper, char drop_point, int distance) {
  bool switch_can = 0;
  servoWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Gripper_Right, Close_Right);
  if (drop_height != 15) {
    lift(drop_height + 3.5);
  } else {
    lift(drop_height + 4);
  }
   // Lazy fix: pauses Core 1 while liftLoop moves the lift on Core 0
  delay(drop_height * 55 + delayALL); // ~425ms (h=5), ~700ms (h=10), ~975ms (h=15)

  if (from_gripper == 'l' && drop_point == 'l') {
    swingGripper('l', Swing_Left + switch_degree - 20);
    swingGripper('r', Swing_Right + 90);
  } else if (from_gripper == 'l' && drop_point == 'c') {
    swingGripper('l', Swing_Left - (switch_degree + 10));
    swingGripper('r', Swing_Right + 90);
  } else if (from_gripper == 'r' && drop_point == 'r') {
    swingGripper('l', Swing_Left + 90);
    swingGripper('r', Swing_Right + switch_degree - 20);  //-10
  } else if (from_gripper == 'r' && drop_point == 'c') {
    swingGripper('l', Swing_Left + 90);
    swingGripper('r', Swing_Right - (switch_degree + 10));  //+10
  } else {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    switchGripper(from_gripper, drop_point);
    switch_can = 1;
  }
  if (drop_height >= 15) {
    moveToCan15(distance);
  } else {
    moveToCan(distance);
  }


  // FF(10, MoveTimerPlace);
  motorStop();  //  delay(delayALL);
  delay(300);
  // if (from_gripper == 'l') {
  //   servoWrite(chanal_Gripper_Left, Open_Left - 15);
  // }
  // if (from_gripper == 'r') {
  //   servoWrite(chanal_Gripper_Right, Open_Right - 15);
  // }
  lift(drop_height + 0.3);
  delay(300);
  releaseCan(from_gripper);
  delay(500);
  BB(30, 500);
  lift(2);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);
  if (from_gripper == 'l') {
    // servoWrite(chanal_Gripper_Left, Open_Left);
    servoWrite(chanal_Gripper_Left, Open_Left + 35);
  }
  if (from_gripper == 'r') {
    // servoWrite(chanal_Gripper_Right, Open_Right);
    servoWrite(chanal_Gripper_Right, Open_Right + 35);
  }
  // setupServo();
  vTaskSuspend(switchGripperTaskHandle);
  BB(30, 525);  // some section may need + 300 offset
  SetArm();
}
void placeCan1Offset_J(int drop_height, char from_gripper, char drop_point, float offset) {
  bool switch_can = 0;
  servoWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Gripper_Right, Close_Right);
  if (drop_height != 15) {
    lift(drop_height + 3.5);
  } else {
    lift(drop_height + 4);
  }
  // Lazy fix: pauses Core 1 while liftLoop moves the lift on Core 0
  delay(drop_height * 55 + delayALL); // ~425ms (h=5), ~700ms (h=10), ~975ms (h=15)

  if (from_gripper == 'l' && drop_point == 'l') {
    swingGripper('l', Swing_Left + switch_degree - 20);
    swingGripper('r', Swing_Right + 90);
  } else if (from_gripper == 'l' && drop_point == 'c') {
    swingGripper('l', Swing_Left - (switch_degree + 10));
    swingGripper('r', Swing_Right + 90);
  } else if (from_gripper == 'r' && drop_point == 'r') {
    swingGripper('l', Swing_Left + 90);
    swingGripper('r', Swing_Right + switch_degree - 20);  //-10
  } else if (from_gripper == 'r' && drop_point == 'c') {
    swingGripper('l', Swing_Left + 90);
    swingGripper('r', Swing_Right - (switch_degree + 10));  //+10
  } else {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    switchGripper(from_gripper, drop_point);
    switch_can = 1;
  }
  if (drop_height >= 15) {
    moveToCan15(SonarDis);
  } else {
    moveToCan(SonarDis);
  }


  // FF(10, MoveTimerPlace);
  motorStop();  //  delay(delayALL);
  delay(300);
  // if (from_gripper == 'l') {
  //   servoWrite(chanal_Gripper_Left, Open_Left - 15);
  // }
  // if (from_gripper == 'r') {
  //   servoWrite(chanal_Gripper_Right, Open_Right - 15);
  // }
  lift(drop_height  + 0.3);
  delay(500);
  releaseCan(from_gripper);
  delay(300);
  BB(30, 500);
  lift(2);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);
  if (from_gripper == 'l') {
    servoWrite(chanal_Gripper_Left, Open_Left + 35);
  }
  if (from_gripper == 'r') {
    servoWrite(chanal_Gripper_Right, Open_Right + 35);
  }
  // setupServo();
  vTaskSuspend(switchGripperTaskHandle);
  BB(30, 525 + offset);  // some section may need + 300 offset
  SetArm();
}
void placeCan2_J(int drop_height, int distance) {
  bool switch_can = 0;
  servoWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Gripper_Right, Close_Right);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);
  if (drop_height != 15) {
    lift(drop_height + 3.5);
  } else {
    lift(drop_height + 4);
  }
  if (drop_height >= 15) {
    moveToCan15(distance);
  } else {
    moveToCan(distance);
  }

  // FF(10, MoveTimerPlace);
  motorStop();  //delay(delayALL);
  // servoWrite(chanal_Gripper_Left, Open_Left - 15);
  // servoWrite(chanal_Gripper_Right, Open_Right - 15);
  lift(drop_height + 0.3);
  delay(500);
  releaseCan('A');
  delay(300);
  BB(30, 500);
  lift(2);
  // servoWrite(chanal_Swing_Left, Swing_Left);
  // servoWrite(chanal_Swing_Right, Swing_Right);
  setupServo();
  vTaskSuspend(switchGripperTaskHandle);
  BB(30, 575);  // some section may need + 300 offset
  SetArm();
}

void grabCanRaw(int pick_height, bool switch_lr) {
  servoWrite(chanal_Gripper_Left, Open_Left);
  servoWrite(chanal_Gripper_Right, Open_Right);
  lift(pick_height);
  delay(100);
  servoCloseLeft();
  servoCloseRight();
  delay(200);
  lift(pick_height + 2);
  delay(200);

  lift(3);
  servoWrite(chanal_Swing_Left, Swing_Left);
  servoWrite(chanal_Swing_Right, Swing_Right);

  // setCan1(30);
}
// Helper function: returns true ONLY ONCE per press (ignores holding)
bool isPressedOnce(int btn) {
  static int lastStateA = 0;
  static int lastStateB = 0;
  static unsigned long lastTimeA = 0;
  static unsigned long lastTimeB = 0;

  int &lastState = (btn == A) ? lastStateA : lastStateB;
  unsigned long &lastTime = (btn == A) ? lastTimeA : lastTimeB;

  int currentState = switchRead(btn);
  bool triggered = false;

  if (currentState == 1 && lastState == 0 && (millis() - lastTime > 50)) {
    triggered = true;
    lastTime = millis();
  }
  if (currentState == 0 && lastState == 1) {
    lastTime = millis();
  }

  lastState = currentState;
  return triggered;
}

void testFF(float speed, float timer, float bonusOffset) {
  int bonus = 0;
  int lastRun = 0;
  int baseTimer = (int)timer;

  lcdClear();
  lcdPrintText(5, 5, "FF TEST", ST77XX_YELLOW);
  lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
  lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
  lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
  lcdPrintText(5, 105, "A:Go  B:Rst", ST77XX_WHITE);

  while (1) {
    // Press A once: run FF(speed, timer + bonus), then add bonusOffset for next run
    if (isPressedOnce(A)) {
      int targetTime = baseTimer + bonus;

      lcdPrintText(5, 30, "Run : " + String(targetTime) + "  ", ST77XX_RED);
      Serial.print("Running FF(");
      Serial.print((int)speed);
      Serial.print(", ");
      Serial.print(targetTime);
      Serial.println(")");

      beep(100);
      FF(speed, targetTime);
      motorStop();

      lastRun = targetTime;
      bonus += (int)bonusOffset;

      // Update screen
      lcdPrintText(5, 30, "Last: " + String(lastRun) + "   ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer + bonus) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +" + String(bonus) + "   ", ST77XX_CYAN);
    }

    // Press B once: reset bonus back to 0
    if (isPressedOnce(B)) {
      bonus = 0;
      beep(200);
      Serial.println("Reset bonus to 0");

      lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
    }
  }
}

void testBB(float speed, float timer, float bonusOffset) {
  int bonus = 0;
  int lastRun = 0;
  int baseTimer = (int)timer;

  lcdClear();
  lcdPrintText(5, 5, "BB TEST", ST77XX_YELLOW);
  lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
  lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
  lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
  lcdPrintText(5, 105, "A:Go  B:Rst", ST77XX_WHITE);

  while (1) {
    // Press A once: run FF(speed, timer + bonus), then add bonusOffset for next run
    if (isPressedOnce(A)) {
      int targetTime = baseTimer + bonus;

      lcdPrintText(5, 30, "Run : " + String(targetTime) + "  ", ST77XX_RED);
      Serial.print("Running BB(");
      Serial.print((int)speed);
      Serial.print(", ");
      Serial.print(targetTime);
      Serial.println(")");

      beep(100);
      BB(speed, targetTime);
      motorStop();

      lastRun = targetTime;
      bonus += (int)bonusOffset;

      // Update screen
      lcdPrintText(5, 30, "Last: " + String(lastRun) + "   ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer + bonus) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +" + String(bonus) + "   ", ST77XX_CYAN);
    }

    // Press B once: reset bonus back to 0
    if (isPressedOnce(B)) {
      bonus = 0;
      beep(200);
      Serial.println("Reset bonus to 0");

      lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
    }
  }
}
void TSF(float speed, float timer, float bonusOffset) {
  int bonus = 0;
  int lastRun = 0;
  int baseTimer = (int)timer;

  lcdClear();
  lcdPrintText(5, 5, "SetFront TEST", ST77XX_YELLOW);
  lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
  lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
  lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
  lcdPrintText(5, 105, "A:Go  B:Rst", ST77XX_WHITE);

  while (1) {
    // Press A once: run FF(speed, timer + bonus), then add bonusOffset for next run
    if (isPressedOnce(A)) {
      int targetTime = baseTimer + bonus;

      lcdPrintText(5, 30, "Run : " + String(targetTime) + "  ", ST77XX_RED);
      Serial.print("Running SetFront(");
      Serial.print((int)speed);
      Serial.print(", ");
      Serial.print(targetTime);
      Serial.println(")");

      beep(100);
      SetFront(speed, targetTime);
      motorStop();

      lastRun = targetTime;
      bonus += (int)bonusOffset;

      // Update screen
      lcdPrintText(5, 30, "Last: " + String(lastRun) + "   ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer + bonus) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +" + String(bonus) + "   ", ST77XX_CYAN);
    }

    // Press B once: reset bonus back to 0
    if (isPressedOnce(B)) {
      bonus = 0;
      beep(200);
      Serial.println("Reset bonus to 0");

      lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
    }
  }
}
void TSB(float speed, float timer, float bonusOffset) {
  int bonus = 0;
  int lastRun = 0;
  int baseTimer = (int)timer;

  lcdClear();
  lcdPrintText(5, 5, "SetBack TEST", ST77XX_YELLOW);
  lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
  lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
  lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
  lcdPrintText(5, 105, "A:Go  B:Rst", ST77XX_WHITE);

  while (1) {
    // Press A once: run FF(speed, timer + bonus), then add bonusOffset for next run
    if (isPressedOnce(A)) {
      int targetTime = baseTimer + bonus;

      lcdPrintText(5, 30, "SetBack : " + String(targetTime) + "  ", ST77XX_RED);
      Serial.print("Running FF(");
      Serial.print((int)speed);
      Serial.print(", ");
      Serial.print(targetTime);
      Serial.println(")");

      beep(100);
      SetBack(speed, targetTime);
      motorStop();

      lastRun = targetTime;
      bonus += (int)bonusOffset;

      // Update screen
      lcdPrintText(5, 30, "Last: " + String(lastRun) + "   ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer + bonus) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +" + String(bonus) + "   ", ST77XX_CYAN);
    }

    // Press B once: reset bonus back to 0
    if (isPressedOnce(B)) {
      bonus = 0;
      beep(200);
      Serial.println("Reset bonus to 0");

      lcdPrintText(5, 30, "Last: -     ", ST77XX_WHITE);
      lcdPrintText(5, 55, "Next: " + String(baseTimer) + "   ", ST77XX_GREEN);
      lcdPrintText(5, 80, "Bns : +0    ", ST77XX_CYAN);
    }
  }
}

void SetFrontWall(float speed, float timer) {
  SetWall();
  lift(4);
  SetFront(speed, timer);
  lift(0);
  SetArm();
}
void testCanImpl() {
  //--- Templates/Legacies
  // get_b(5); //คีบ แล้ว(ยก)
  // delay(2000);
  // setCan1(30); // มีระยะกางมือจับเล็กน้อย(open)
  // delay(2000);
  // drop_b(30); //ปล่อยกระป๋อง มีระยะกางมือจับเล็กน้อยก่อน(open)
  // lift(0);
  // STOP();

  // PickCan(5);

  // setCan1(18);
  // delay(2000);
  // STOP();drop_b(18);
  // STOP();lift(0);

  // SetBack(25, 400);
  // spinDegree(-90);

  // pickCanRehydrated(5, NO_SWITCH_LR);STOP(); // Test 5 cm height
  // STOP();pickCanRehydrated(5, SWITCH_LR);STOP();
  // pickCanRehydrated(0, NO_SWITCH_LR);STOP(); // Test Ground height
  // pickCanRehydrated(0, SWITCH_LR);
  // placeCan1Rehydrated(5, SonarDis, 'l', 'l');
  // placeCan1Rehydrated(10, SonarDis, 'r', 'c');
  // pickCanRehydrated(5,NO_SWITCH_LR);
  // STOP();
  // placeCan2_J(15,SonarDis);
  // pickCanRehydrated(5, NO_SWITCH_LR);


  //---
  //--- Green
  SetBack(25, 450, 'L');
  pickCanRehydrated(0);
  spinDegree(90);
  FF(40, 800);
  // SetFront(25,400,'L'); // temporary remove due to environment
  spinDegree(-90);  // temporary filler
  // placeCan2_J(5);
  placeCan1_J(5, 'r', 'c');
  placeCan1_J(5, 'l', 'l');
  STOP();

  //--- Yellow
  SetBack(25, 490, 'R');
  BB(40, 750);
  SetBack(25, 450, 'L');
  pickCanRehydrated(5);
  spinDegree(90);
  FF(40, 800);
  // SetFront(25,400,'L'); // temporary remove due to environment
  spinDegree(-90);  // temporary filler
  // placeCan2_J(10);
  placeCan1_J(10, 'l', 'c');
  placeCan1_J(10, 'r', 'r');
  STOP();

  //--- Red
  SetBack(25, 490, 'R');
  BB(40, 750);
  SetBack(25, 450, 'L');
  pickCanRehydrated(5);
  spinDegree(90);
  FF(40, 800);
  // SetFront(25,400,'L'); // temporary remove due to environment
  spinDegree(-90);  // temporary filler
  // placeCan2_J(15);
  placeCan1_J(15, 'l', 'c');
  placeCan1_J(15, 'r', 'r');
}
