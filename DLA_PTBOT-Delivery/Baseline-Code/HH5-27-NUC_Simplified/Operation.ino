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

  Forward_60(1, 'L');
  Backward_60(1, 'L');
  Backward_60(1, 'L');
  Backward_60(2);
  SetBack(25, 125, 'R');
  Forward_60(2);
  PickManual(5);
  PutStock('A');
}

void Mission_2() {
  BalanceArm('A');
  Backward_60(2);
  SetBack(25, 125, 'L');
  Forward_60(2, 'R');
  Forward_60(1, 'R');
  Forward_60(1, 'R');
  SetFront(25, 175);
  Backward_60(1, 'L');

  Backward_40(2);
  SetBack(25, 150, 'L');
  Backward_40(2);
  SetBack(25, 125, 'R');
  Backward_Chopsticks();

  SetBack(25, 150, 'L');
  Forward_60(1, 'L');
  Forward_60(1, 'L');
  SetBack(25, 125, 'R');
  PickManual(0);
}

void Mission_3() {
  BalanceArm('C');
}

void Mission_4() {
}