// SB: I125 O150  50-75
// SF: I175 O200

void Can2() {
  // LRC_051015();
  Block2_1();
  Block2_2();
  Block2_3();
  Block2_4();
}

void Block2_1() {
  KA();
  ForwardBlock60(1);
  SetFront(25, 175, 'L');
  ForwardBlock60(1);
  SetFront(25, 175, 'L');
  PickManual(5);

  KC();
  BackwardBlock60(1, 'R');
  ForwardBlock60(1, 'R');
  BackwardBlock60(2);
  SetBack(25, 150, 'L');
  placeCan1Manual(5, 'l', 'c');

  KC();
  spinDegree(90);
  ForwardBlock60(2, 'L');
  BackwardBlock60(2);
  SetBack(25, 125, 'L');
  BackwardBlock60(2);
  SetBack(25, 150, 'R');
  placeCan1Manual(15, 'r', 'r');
}

void Block2_2() {
  KA();
  spinDegree(-90);
  ForwardBlock60(2);
  SetFront(25, 200, 'R');
  SetBack(25, 125);
  ForwardBlock60(1, 'R');
  PickManual(5);

  KC();
  spinDegree(-90);
  BackwardBlock60(1);
  SetBack(25, 125, 'L');
  BackwardBlock60(2);
  SetBack(25, 150, 'R');
  placeCan1Manual(15, 'l', 'l');

  KC();
  spinDegree(-90);
  ForwardBlock60(2);
  SetFront(25, 200, 'R');
  SetBack(25, 125);
  ForwardBlock60(2, 'R');
  BackwardBlock60(2);
  SetBack(25, 50);
  ForwardBlock60(1, 'L');
  placeCan1Manual(10, 'r', 'c');
}

void Block2_3() {
  KA();
  spinDegree(90);
  ForwardBlock60(1, 'R');
  BackwardBlock60(1);
  SetBack(25, 125, 'L');
  PickManual(0);

  KC();
  spinDegree(90);
  ForwardBlock60(1, 'L');
  BackwardBlock60(2);
  SetBack(25, 100, 'L');
  placeCan1Manual(5, 'l', 'l');

  KC();
  spinDegree(90);
  SetBack(25, 75);
  ForwardBlock60(1, 'L');
  placeCan1Manual(10, 'r', 'r');
}

void Block2_4() {
  KA();
  SetBack(25, 125, 'R');
  ForwardBlock60(1, 'R');
  ForwardBlock60(1, 'R');
  ForwardBlock60(1, 'R');
  BackwardBlock60(1);
  SetBack(25, 125, 'R');
  BackwardBlock60(1);
}

void LRC_051015() {
  // 2LR55
  PickManual(5);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan2Manual(5, 'l', 'r');

  STOP();  // 2LC510
  PickManual(5);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan2Manual(10, 'l', 'c');

  STOP();  // 2CR515
  PickManual(5);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan2Manual(15, 'c', 'r');

  STOP();  // 1LL05
  PickManual(0);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan1Manual(5, 'l', 'l');

  STOP();  // 1LC010
  PickManual(0);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan1Manual(10, 'l', 'c');

  STOP();  // 1RR015
  PickManual(0);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan1Manual(15, 'r', 'r');

  STOP();  // 1RC015
  PickManual(0);
  SetBack(25, 100, 'R');
  ForwardBlock60(1);
  SetFront(25, 200, 'L');
  placeCan1Manual(15, 'r', 'c');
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