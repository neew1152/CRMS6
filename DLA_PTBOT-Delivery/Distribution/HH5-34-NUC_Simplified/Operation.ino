// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 200, Out Block 225

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Forward_100(1);
  SetFront(25, 200, 'R');
  Forward_100(1);
  SetFront(25, 200, 'R');
  Forward_100(2, 'R');
  Backward_100(2);
  SetBack(25, 125, 'L');
  PickManual(5);

  BalanceArm('C');
  Spin('R');
  Forward_100(2, 'R');
  Forward_100(1, 'R');
  Forward_100(1, 'L');
  Forward_100(1);
  SetFront(25, 200, 'R');
  place2Manual(5, 'l', 'r');
}

void Mission_2() {
  BalanceArm('A');
  SetBack(25, 125, 'R');
  Forward_100(1);
  SetFront(25, 200, 'L');
  PickManual(0);

  PutStock('A');
  BalanceArm('A');
  Backward_100(1, 'R');
  Forward_100(2);
  SetFront(25, 225, 'R');
  SetBack(25, 175);
  Forward_Chopsticks();
  Spin('L');
  SetFront(25, 200, 'R');
  PickManual(5);

  BalanceArm('C');
  Spin('L');
  SetFront(25, 250, 'L');
  Forward_Chopsticks();
  SetFront(25, 225, 'L');
  SetBack(25, 125);
  Forward_100(1, 'L');
  place1Manual(11, 'l', 'c');
  PickStock('L');
  place1Manual(11, 'l', 'l');
}

void Mission_3() {
  SwitchHand('R');
  PickStock('R');
  BalanceArm('C');

  Spin('R');
  Forward_100(2);
  SetFront(25, 200, 'L');
  Forward_100(2);
  SetFront(25, 200, 'R');
  Backward_40(2.1, 'L');
  Forward_40(2);

  SetFront(25, 225, 'R');
  Forward_100(1);
  SetFront(25, 200, 'L');
  Backward_100(1, 'R');
  Forward_100(1);
  SetFront(25, 200, 'L');
  Forward_100(2);
  SetFront(25, 225, 'L');
  Forward_100(2);
  SetGround();
  place2Manual(15, 'l', 'r');
}

void Mission_4() {
  BalanceArm('A');
  Backward_100(2);
  SetBack(25, 125, 'L');
  Forward_100(2);
  SetFront(25, 200, 'L');
  Backward_100(1, 'L');
  Forward_100(1);
  SetFront(25, 200, 'R');
  Backward_100(2);
}