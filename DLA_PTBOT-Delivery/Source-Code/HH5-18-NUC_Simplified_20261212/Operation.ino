// SetBack Timer: In Block 125, Out Block 150 (±25 Place Center and Side, It's to avoid object collisions.)
// SetFront Timer: In Block 175, Out Block 200

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Backward_60(3);
  SetBack(25, 125, 'L');
  Forward_60(2);
  SetFront(25, 175, 'L');
  Backward_60(1, 'L');
  Forward_60(1);
  SetFront(25, 200, 'L');
  SetBack(25, 125);
  Forward_60(1);
  PickManual(0);

  BackwardExtend_PickManual();
  BalanceArm('C');
  Spin('R');
  Backward_60(4, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  Forward_60(2);
  place1Manual(15, 'l', 'c');

  BalanceArm('C');
  Backward_60(2);
  SetBack(25, 150, 'R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Forward_60(1, 'L');
  SetBack(25, 125, 'R');
  place1Manual(10, 'r', 'c');
}

void Mission_2() {
  BalanceArm('A');
  Spin('R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  PickManual(5);

  BalanceArm('C');
  Spin('R');
  Forward_60(1);
  SetFront(25, 175, 'L');
  place1Manual(10, 'r', 'r');

  BalanceArm('C');
  Backward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  Backward_Chopsticks();
  SetBack(25, 125, 'R');
  place1Manual(5, 'l', 'l');
}

void Mission_3() {
  BalanceArm('A');
  SetBack(25, 125, 'R');
  Backward_Chopsticks();
  SetBack(25, 150, 'L');
  SetBack(25, 125);
  Forward_60(2, 'L');
  Forward_60(1, 'L');
  Backward_60(1);
  Forward_60(1);
  SetFront(25, 175, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  PickManual(5);

  BalanceArm('C');
  Spin('R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Backward_60(1);
  SetBack(25, 100, 'L');
  Forward_60(2);
  place1Manual(15, 'l', 'l');

  BalanceArm('C');
  Backward_60(2);
  SetBack(25, 150, 'L');
  Backward_60(3);
  SetBack(25, 125, 'L');
  SetFront(25, 200);
  Backward_Chopsticks();
  SetBack(25, 125, 'R');
  place1Manual(5, 'r', 'r');
}

void Mission_4() {
  BalanceArm('A');
  SetBack(25, 125, 'R');
  Backward_Chopsticks();
  SetBack(25, 150, 'L');
  SetBack(25, 125);
  Forward_60(2, 'L');
  Backward_60(4);

  SetBack(25, 150, 'L');
  Forward_60(1);
  SetFront(25, 175, 'L');
  Backward_60(1, 'L');
  Backward_60(1);
  SetBack(25, 125, 'L');
  Backward_60(2);
  SetBack(25, 125, 'L');
  Backward_60(3);
}