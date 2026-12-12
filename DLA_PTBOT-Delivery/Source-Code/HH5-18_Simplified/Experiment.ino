// SetBack Timer: In Block 125, Out Block 150 (±25 Place Center and Side, It's to avoid object collisions.)
// SetFront Timer: In Block 175, Out Block 200

void Experiment() {
  // LRC_051015();
  Lab_1();
  Lab_2();
  Lab_3();
  Lab_4();
}

void Lab_1() {
  BalanceArm('A');
  Backward_60(0.75, 'L');
  SetBack(25, 150);
  Forward_60(1, 'R');
  PickManual(5);

  BalanceArm('C');
  SetBack(25, 125, 'L');
  Forward_60(1, 'R');
  Forward_60(2, 'R');
  Backward_60(2);
  SetBack(25, 125, 'L');
  place1Manual(10, 'l', 'l');

  BalanceArm('C');
  Spin('R');
  Forward_60(2, 'L');
  Backward_60(1, 'L');
  Forward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 75, 'L');
  place1Manual(5, 'r', 'c');
}

void Lab_2() {
  BalanceArm('A');
  SetBack(25, 125, 'R');
  Forward_60(1);
  SetFront(25, 175, 'L');
  PickManual(0);

  BalanceArm('C');
  Spin('R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  place1Manual(5, 'r', 'r');

  BalanceArm('C');
  SetBack(25, 125, 'R');
  Forward_60(1, 'L');
  Backward_60(1, 'L');
  Backward_60(2);
  SetBack(25, 175, 'L');
  place1Manual(15, 'l', 'c');
}

void Lab_3() {
  BalanceArm('A');
  Spin('R');
  SetBack(25, 125);
  Forward_60(1, 'L');
  Backward_60(1, 'L');
  BalanceArm('C');
  PickManual(5);

  BalanceArm('C');
  Spin('R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  place1Manual(10, 'r', 'r');

  BalanceArm('C');
  SetBack(25, 150, 'R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  place1Manual(15, 'l', 'l');
}

void Lab_4() {
  BalanceArm('A');
  Spin('L');
  Backward_60(3);
  SetBack(25, 125, 'R'); 
  Forward_60(2);
  SetFront(25, 175, 'R');
  Backward_60(1);
}

void LRC_051015() {
  // 2LR55
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place2Manual(5, 'l', 'r');

  STOP();  // 2LC510
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place2Manual(10, 'l', 'c');

  STOP();  // 2CR515
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place2Manual(15, 'c', 'r');

  STOP();  // 1LL05
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(5, 'l', 'l');

  STOP();  // 1LC010
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(10, 'l', 'c');

  STOP();  // 1RR015
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(15, 'r', 'r');

  STOP();  // 1RC015
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(15, 'r', 'c');
}

void test_stock() {
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  while (1) {
    STOP();
    lift(0);
    servoArmWrite(chanal_Swing_Left, Swing_Left);
    servoArmWrite(chanal_Swing_Right, Swing_Right);
    delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
    delay(500);

    stockIn('l', 'l', true);
    delay(500);
    stockIn('r', 'r', true);
    delay(500);
    stockOut('l', true);
    delay(500);
    stockOut('r', true);
    delay(500);
  }
}