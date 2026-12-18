int Swing_Left_Out = Swing_Left + 60;      // S0 สวิงแขนซ้าย (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Right_Out = Swing_Right + 60;    // S1 สวิงแขนขวา (เพิ่มอ้าออก ลดหุบเข้า)
int Open_Switch_Left = 93;                 // S2 เปิดมือซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Open_Switch_Right = 99;                // S3 เปิดมือขวา (เพิ่มหุบเข้า ลดอ้าออก)
int Open_Stock_Left = Open_Left - 45;      // S2 เปิดมือซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Open_Stock_Right = Open_Right - 45;    // S2 เปิดมือขวา (เพิ่มหุบเข้า ลดอ้าออก)
int Chopsticks_Speed = 20;
int Chopsticks_Timer = 3000;
int BackwardExtend_Speed = 60;
int BackwardExtend_Timer = 100;

void BalanceHand(char position) {
  switch (position) {
    case 'A':
      servoArmWrite(chanal_Gripper_Left, Close_Left + 15);
      servoArmWrite(chanal_Gripper_Right, Close_Right + 15);
      break;
    case 'C':
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      break;
    case 'O':
      servoArmWrite(chanal_Gripper_Left, Open_Left);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      break;
  }
}

void BalanceArm(char position) {
  switch (position) {
    case 'A':
      BalanceHand('A');
      servoArmWrite(chanal_Swing_Left, Swing_Left - 30);
      servoArmWrite(chanal_Swing_Right, Swing_Right - 30);
      break;
    case 'C':
      BalanceHand('C');
      servoArmWrite(chanal_Swing_Left, Swing_Left - 13);
      servoArmWrite(chanal_Swing_Right, Swing_Right - 13);
      break;
    case 'O':
      BalanceHand('O');
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      break;
    case 'S':
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      break;
    case 'W':
      BalanceHand('C');
      servoArmWrite(chanal_Swing_Left, Swing_Left + 75);
      servoArmWrite(chanal_Swing_Right, Swing_Right + 75);
      break;
  }
  delay(200);
}

void BalanceStock(char position) {
  switch (position) {
    case 'I':
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      break;
    case 'O':
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      break;
  }
}

void PickStock(char arm) {
  switch (arm) {
    case 'A':
      lift(14);
      BalanceHand('O');
      BalanceStock('O');
      delay(750);
      servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
      delay(500);
      lift(7);
      delay(500);
      BalanceHand('C');
      delay(500);
      lift(13);
      delay(750);
      BalanceStock('I');
      BalanceArm('S');
      lift(3);
      break;
    case 'L':
      lift(14);
      servoArmWrite(chanal_Gripper_Left, Open_Left);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      delay(750);
      servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
      delay(500);
      lift(6);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      delay(500);
      lift(13);
      delay(750);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      lift(3);
      break;
    case 'R':
      lift(14);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      delay(750);
      servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
      delay(500);
      lift(7);
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      delay(500);
      lift(13);
      delay(750);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      lift(3);
      break;
  }
}

void PutStock(char arm) {
  switch (arm) {
    case 'A':
      lift(14);
      BalanceHand('C');
      BalanceStock('O');
      delay(750);
      servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
      delay(500);
      lift(7);
      delay(750);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(750);
      servoArmWrite(chanal_Gripper_Left, Open_Stock_Left);
      servoArmWrite(chanal_Gripper_Right, Open_Stock_Right);
      delay(500);
      BalanceStock('I');
      delay(500);
      BalanceArm('S');
      delay(500);
      BalanceHand('O');
      lift(3);
      break;
    case 'L':
      lift(14);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      delay(750);
      servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
      delay(500);
      lift(6);
      delay(750);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      delay(750);
      servoArmWrite(chanal_Gripper_Left, Open_Stock_Left);
      delay(500);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      delay(500);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      lift(3);
      break;
    case 'R':
      lift(14);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      delay(750);
      servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
      delay(500);
      lift(7);
      delay(750);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(750);
      servoArmWrite(chanal_Gripper_Right, Open_Stock_Right);
      delay(500);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      delay(500);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      lift(3);
      break;
  }
}

void SwitchHand(char origin) {
  switch (origin) {
    case 'L':
      BalanceArm('S');
      servoArmWrite(chanal_Gripper_Right, Open_Switch_Right);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right - 30);
      delay(200);
      servoArmWrite(chanal_Swing_Left, Swing_Left - 30);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      delay(200);
      servoArmWrite(chanal_Gripper_Left, Open_Switch_Left);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      delay(200);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      break;
    case 'R':
      BalanceArm('S');
      servoArmWrite(chanal_Gripper_Left, Open_Switch_Left);
      delay(200);
      servoArmWrite(chanal_Swing_Left, Swing_Left - 30);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right - 30);
      delay(200);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Open_Switch_Right);
      delay(200);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      break;
  }
}

void SetGround() {
  lift(0);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
  delay(750);
  BalanceHand('C');
  lift(3);
}

void Forward_40(float numblock) {
  MoveBlock40(numblock);
}

void Forward_40(float numblock, char select) {
  MoveBlock40(numblock, select);
}

void Forward_60(float numblock) {
  MoveBlock60(numblock);
}

void Forward_60(float numblock, char select) {
  MoveBlock60(numblock, select);
}

void Backward_40(float numblock) {
  BackBlock40(numblock);
}

void Backward_40(float numblock, char select) {
  BackBlock40(numblock, select);
}

void Backward_60(float numblock) {
  BackBlock60(numblock);
}

void Backward_60(float numblock, char select) {
  BackBlock60(numblock, select);
}

void Backward_Chopsticks() {
  BB(Chopsticks_Speed, Chopsticks_Timer);
}

void Spin(char select) {
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
}

void PickManual(int pick_height, float distance) {
  BalanceArm('O');
  lift(pick_height);
  if (distance != pick_can_floor) {
    moveToCanPick(distance);
  } else {
    motorTimeDegree(15, 875);
    motorTimeDegree(7, 1250);
  }
  lift(pick_height - 1);
  delay(250);
  BalanceHand('C');
  delay(250);
  lift(pick_height + 3);
  delay(500);
  BB(25, after_pick_can_distance);
  lift(3);
}

void dropManual(int drop_height, char gripper) {
  switch (gripper) {
    case 'l':
      lift(drop_height - 1);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Open_Left);
      break;
    case 'r':
      lift(drop_height - 1);
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      break;
    case 'a':
      lift(drop_height - 1);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(500);
      BalanceHand('O');
      break;
  }
}

void place1Manual(int drop_height, char from_gripper, char drop_point) {
  bool switch_can = 0;
  BalanceHand('C');
  BalanceArm('S');
  lift(drop_height + 2);
  delay(500);
  switch (from_gripper) {
    case 'l':
      servoArmWrite(chanal_Swing_Right, Swing_Right_Out);
      swingGripper('l', drop_point == 'c' ? Swing_Left_center : Swing_Left_side);
      break;
    case 'r':
      servoArmWrite(chanal_Swing_Left, Swing_Left_Out);
      swingGripper('r', drop_point == 'c' ? Swing_Right_center : Swing_Right_side);
      break;
    default:
      vTaskResume(switchGripperTaskHandle);
      delay(10);
      switchGripper(from_gripper, drop_point);
      switch_can = 1;
      break;
  }
  switch (drop_point) {
    case 'c':
      moveToCanPlace(place_can_distance + 1);
      break;
    default:
      moveToCanPlace(place_can_distance + 2);
      break;
  }
  motorStop();
  setAngleOffset();
  current_degree = 0;
  if (switch_can == 0) dropManual(drop_height, from_gripper);
  else dropManual(drop_height, drop_point);
  BB(25, after_place_can_distance);
  lift(3);
  BalanceArm('S');
  BalanceHand('C');
  vTaskSuspend(switchGripperTaskHandle);
}

void place2Manual(int drop_height, char left_gripper, char right_gripper) {
  BalanceArm('S');
  BalanceHand('C');
  lift(drop_height + 2);
  delay(500);
  switch (left_gripper) {
    case 'l':
      swingGripper('l', Swing_Left);
      swingGripper('r', right_gripper == 'c' ? Swing_Right_center : Swing_Right);
      break;
    case 'c':
      swingGripper('l', Swing_Left_center);
      swingGripper('r', Swing_Right_side);
      break;
  }
  switch (left_gripper) {
    case 'c':
      moveToCanPlace(place_can_distance + 2.5);
      break;
    default:
      moveToCanPlace(place_can_distance + 2);
      break;
  }
  motorStop();
  setAngleOffset();
  current_degree = 0;
  switch (left_gripper) {
    case 'l':
      if (right_gripper == 'r') {
        dropManual(drop_height, 'a');
      } else {
        dropManual(drop_height, 'r');
        dropManual(drop_height, 'l');
      }
      break;
    case 'c':
      dropManual(drop_height, 'l');
      dropManual(drop_height, 'r');
      break;
  }
  BB(25, after_place_can_distance);
  lift(3);
  BalanceArm('S');
  BalanceHand('C');
  vTaskSuspend(switchGripperTaskHandle);
}