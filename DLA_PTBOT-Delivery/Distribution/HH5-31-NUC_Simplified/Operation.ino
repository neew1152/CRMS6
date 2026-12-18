// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 175, Out Block 200

void Operation() {
  Mission_1();
  STOP();
  Mission_2();
  STOP();
  Mission_3();
  STOP();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Forward_60(2, 'L');
  Forward_60(1, 'L');
  Backward_60(1);
  delay(500);
  Forward_60(1, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  SetBack(25, 150);
  PickManual(0);

  PutStock('A');
  BalanceArm('A');
  Spin('R');
  Forward_60(2, 'R');
  Forward_60(1, 'L');
  Backward_60(2);
  delay(750);
  Forward_60(1, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  PickManual(5);
}

void Mission_2() {
  BalanceArm('C');
  Spin('R');
  Forward_60(1, 'R');
  Forward_60(1, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  Backward_Chopsticks();
  SetBack(25, 125, 'R');
  place1Manual(5, 'l', 'c');

  PickStock('L');
  place1Manual(6, 'l', 'l');

  SwitchHand('R');
  PutStock('L');
  BalanceArm('A');
  Spin('R');
  Backward_Chopsticks();
  SetBack(25, 150, 'L');
  SetBack(25, 125);
  Forward_60(2, 'L');
  Backward_40(4);
  SetBack(25, 150, 'R');
  PickManual(5);
}

void Mission_3() {
  BalanceArm('C');
  Backward_60(1);
  SetBack(25, 125, 'R');
  Backward_60(1, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  Backward_60(2);
  SetBack(25, 125, 'R');
  Forward_60(2);
  place1Manual(10, 'r', 'c');

  PickStock('R');
  place1Manual(11, 'r', 'r');
  SwitchHand('L');
  PutStock('R');

  BalanceArm('A');
  Backward_60(2);
  SetBack(25, 125, 'L');
  Forward_60(2);
  SetFront(25, 175, 'L');
  Backward_60(1, 'L');
  Forward_60(1);
  SetFront(25, 200, 'L');
  SetBack(25, 125);
  Forward_60(1, 'R');
  Backward_40(4, 'R');
  Backward_40(1);
  SetBack(25, 125, 'L');
  PickStock('A');
  SetGround();
  place2Manual(15, 'l', 'r');
}

void Mission_4() {
  BalanceArm('A');
  SetBack(25, 125, 'L');
  Backward_60(2);
}