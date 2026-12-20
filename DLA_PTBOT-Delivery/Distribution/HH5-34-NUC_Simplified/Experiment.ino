// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 150, Out Block 175

void Experiment() {
  // LRC_051015();
  Lab_1();
  // Lab_2();
  // Lab_3();
  // Lab_4();
}

void Lab_1() {
  BalanceArm('A');
  SetFront(25, 150, 'L');
  PickManual(5);
  PutStock('A');
  BalanceArm('A');
  SetBack(25, 125, 'L');
  Forward_60(1);
  PickStock('A');
  SetGround();
  place2Manual(5, 'l', 'r');
  
  BackwardExtend(150);
  BalanceArm('A');
  Spin('R');
  SetBack(25, 125);
  PickManual(0);
  PutStock('L');
  SwitchHand('R');
  BalanceArm('C');
  Spin('R');
  Backward_60(1, 'L');
  place1Manual(10, 'l', 'c');
  PickStock('L');
  SetGround();
  place1Manual(10, 'l', 'l');
  BalanceArm('A');
}

void Lab_2() {
}

void Lab_3() {
}

void Lab_4() {
}

void LRC_051015() {
  // 2LR55
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  SetGround();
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