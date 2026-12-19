// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 150, Out Block 175

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Backward_60(1);
  SetBack(25, 125, 'L');
  SetBack(25, 75);
  Forward_60(2, 'R');
  PickManual(0);
  PutStock('A');

  BalanceArm('A');
  Spin('R');
  Backward_60(1, 'L');
  Forward_60(1, 'L');
  SetBack(25, 150);
  Forward_60(1, 'L');
  PickManual(5);

  BalanceArm('C');
  SetBack(25, 125, 'R');
  FF(Chopsticks_Speed, Chopsticks_Timer);
  Spin('R');
  SetFront(25, 150);
  Backward_60(2, 'L');
  Forward_60(1);
  SetFront(25, 150, 'L');
  Forward_60(1);
  SetFront(25, 175, 'L');
  place1Manual(10, 'r', 'c');
  PickStock('R');
  place1Manual(11, 'r', 'r');
}

void Mission_2() {
  SwitchHand('L');
  PutStock('R');
  BalanceArm('A');

  SetBack(25, 125, 'L');
  Forward_60(1);
  SetFront(25, 175, 'L');
  Backward_40(5, 'R');
  Backward_40(1);
  SetBack(25, 125, 'R');
  Forward_60(1);
  PickStock('A');
  place2Manual(6, 'l', 'r');
}

void Mission_3() {
  BalanceArm('A');
  Backward_60(1, 'L');
  SetBack(25, 125, 'L');
  Forward_60(1);

  PickManual(5);
  BalanceArm('C');
  Backward_60(1, 'R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Backward_60(1, 'L');
  Forward_60(1);
  SetFront(25, 150, 'L');
  Forward_60(1);
  FF(Chopsticks_Speed, Chopsticks_Timer);
  SetGround();
  place2Manual(15, 'l', 'r');
}

void Mission_4() {
  BalanceArm('A');
  Spin('R');
  SetFront(25, 150);
  Backward_60(2, 'L');
  Backward_40(4, 'R');
  Forward_60(1, 'R');
  Forward_60(2);
  SetFront(25, 150, 'L');
  Forward_60(1);
}