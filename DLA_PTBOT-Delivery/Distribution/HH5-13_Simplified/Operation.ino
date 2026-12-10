// SB: I125 O150 | ±50
// SF: I175 O200

void Operation() {
  // Mission_1();
  Mission_2();
  // Mission_3();
  // Mission_4();
}

void Mission_1() {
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
  spinDegree(90);
  Forward_60(2, 'L');
  Backward_60(1, 'L');
  Forward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 75, 'L');
  place1Manual(5, 'r', 'c');
}

void Mission_2() {
  // BalanceArm('A');
  SetBack(25, 125, 'R');
  Forward_60(1);
  SetFront(25, 175, 'L');
  PickManual(0);

  BalanceArm('C');
  spinDegree(90);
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

void Mission_3() {
  BalanceArm('A');
  spinDegree(90);
  SetBack(25, 125);
  Forward_60(1, 'L');
  Backward_60(1, 'L');
  BalanceArm('C');
  PickManual(5);

  BalanceArm('C');
  spinDegree(90);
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

void Mission_4() {
  BalanceArm('A');
  spinDegree(-90);
  Backward_60(3);
  SetBack(25, 125, 'R'); 
  Forward_60(2);
  SetFront(25, 175, 'R');
  Backward_60(1);
}