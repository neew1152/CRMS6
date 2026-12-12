// SB: I125 O150 | ±50
// SF: I175 O200

void Experiment() {
  // LRC_051015();
  Lab_1();
  Lab_2();
  Lab_3();
  Lab_4();
}

void Lab_1() {
  BalanceArm('C');
  Forward_60(1);
  SetFront(25, 175, 'L');
  Forward_60(1);
  SetFront(25, 175, 'L');
  PickManual(5);

  BalanceArm('C');
  Backward_60(1, 'R');
  Forward_60(1, 'R');
  Backward_60(2);
  SetBack(25, 150, 'L');
  place1Manual(5, 'l', 'c');

  BalanceArm('C');
  spinDegree(90);
  Forward_60(2, 'L');
  Backward_60(2);
  SetBack(25, 125, 'L');
  Backward_60(2);
  SetBack(25, 150, 'R');
  place1Manual(15, 'r', 'r');
}

void Lab_2() {
  BalanceArm('C');
  spinDegree(-90);
  Forward_60(2);
  SetFront(25, 200, 'R');
  SetBack(25, 125);
  Forward_60(1, 'R');
  PickManual(5);

  BalanceArm('C');
  spinDegree(-90);
  Backward_60(1);
  SetBack(25, 125, 'L');
  Backward_60(2);
  SetBack(25, 150, 'R');
  place1Manual(15, 'l', 'l');

  BalanceArm('C');
  spinDegree(-90);
  Forward_60(2);
  SetFront(25, 200, 'R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Backward_60(2);
  SetBack(25, 50);
  Forward_60(1, 'L');
  place1Manual(10, 'r', 'c');
}

void Lab_3() {
  BalanceArm('C');
  spinDegree(90);
  Forward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  PickManual(0);

  BalanceArm('C');
  spinDegree(90);
  Forward_60(1, 'L');
  Backward_60(2);
  SetBack(25, 100, 'L');
  place1Manual(5, 'l', 'l');

  BalanceArm('C');
  spinDegree(90);
  SetBack(25, 75);
  Forward_60(1, 'L');
  place1Manual(10, 'r', 'r');
}

void Lab_4() {
  BalanceArm('C');
  SetBack(25, 125, 'R');
  Forward_60(1, 'R');
  Forward_60(1, 'R');
  Forward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 125, 'R');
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