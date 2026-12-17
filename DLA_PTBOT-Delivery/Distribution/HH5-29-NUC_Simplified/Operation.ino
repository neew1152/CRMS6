// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 175, Out Block 200

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Backward_40(2);
  SetBack(25, 150, 'R');
  Backward_40(2);
  SetBack(25, 150, 'L');

  Forward_60(1);
  SetFront(25, 175, 'L');
  Backward_60(1, 'L');
  Backward_60(1, 'L');
  Backward_60(2);
  SetBack(25, 125, 'R');
  Forward_60(2);
  PickManual(5);
  PutStock('R');

  BalanceArm('C');
  Backward_60(2);
  SetBack(25, 125, 'L');
  Forward_60(2, 'L');
  Backward_60(1, 'L');
  Forward_60(1, 'L');
  SetBack(25, 125);
  Forward_60(1, 'R');

  Backward_40(2);
  SetBack(25, 150, 'L');
  Backward_40(2);
  SetBack(25, 150, 'R');
  Backward_Chopsticks();
  SetBack(25, 150, 'L');
  Forward_60(1, 'L');
  Forward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 175, 'L');
  place1Manual(5, 'l', 'c');
}

void Mission_2() {
  BalanceArm('A');
  Spin('R');
  Forward_60(1);
  SetFront(25, 175, 'L');
  PickManual(0);
  PutStock('L');
  SwitchHand('R');
  PickStock('R');
  BalanceArm('C');

  Backward_60(1);
  SetBack(25, 150, 'R');
  Forward_60(1, 'L');
  Forward_60(1, 'L');
  Backward_60(1);
  delay(500);
  Forward_60(1, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  place2Manual(15, 'l', 'r');
}

void Mission_3() {
  BalanceArm('A');
  Spin('R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  Forward_60(2);
  PickManual(5);
  PutStock('R');
  BalanceArm('C');

  Backward_60(2);
  SetBack(25, 125, 'R');
  Forward_60(2, 'R');
  Forward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  place1Manual(5, 'l', 'l');
}

void Mission_4() {
  BalanceArm('A');
  Spin('R');
  Forward_60(1, 'L');
  Backward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 150, 'L');
  Backward_Chopsticks();
  SetBack(25, 125, 'L');
  Backward_40(2);
  SetBack(25, 150, 'R');
  Backward_40(2);
  SetBack(25, 150, 'R');
  PickStock('A');
  place2Manual(10, 'l', 'r');

  BalanceArm('A');
  Spin('R');
  Backward_40(2);
  SetBack(25, 150, 'L');
  Backward_40(2);
}