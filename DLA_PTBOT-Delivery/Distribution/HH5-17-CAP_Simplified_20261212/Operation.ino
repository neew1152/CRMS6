// SB: I125 O150 | ±50
// SF: I175 O200

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Backward_60(3, 'L');
  SetBack(25, 150);
  Forward_60(2, 'L');
  Backward_60(1, 'L');
  Forward_60(1);
  SetFront(25, 185, 'L');
  Forward_60(1);
  PickManual(0);

  BalanceArm('C');
  Backward_60(0.1);
  spinDegree(-90);
  SetBack(25, 150);
  Forward_60(4.2, 'L');

  Backward_60(1);
  SetBack(25, 200, 'L');
  Forward_60(2);
  place1Manual(15, 'l', 'c');

  BalanceArm('C');
  Backward_60(2);
  SetBack(25, 175, 'R');
  SetBack(25, 175);
  Forward_60(2, 'R');
  SetBack(25, 175);
  Forward_60(1);
  place1Manual(10, 'r', 'c');
}

void Mission_2() {
  BalanceArm('A');
  spinDegree(90);
  Backward_60(1);
  SetBack(25, 150, 'L');
  PickManual(5);
  BalanceArm('C');

  spinDegree(90);
  Forward_60(1);
  SetFront(25, 175, 'L');
  place1Manual(10, 'r', 'r');

  BalanceArm('C');
  Backward_60(1);
  SetBack(25, 175, 'R');
  Backward_60(1, 'R');
  Forward_40(2.2);
  SetFront(25, 200, 'L');
  place1Manual(5, 'l', 'c');

}

void Mission_3() {
  BalanceArm('A');
  SetBack(25, 125);
  spinDegree(-90);
  Forward_40(2.2);
  SetFront(25, 175, 'R');
  SetBack(25, 175);
  Forward_60(2, 'R');
  Backward_60(1, 'L');
  Forward_60(1);
  Backward_60(1, 'R');
  Backward_60(1);
  SetBack(25, 150, 'L');
  PickManual(5);
  BalanceArm('C');

  spinDegree(90);
  Forward_60(2, 'R');
  Backward_60(1);
  SetBack(25, 150, 'L');
  Forward_60(2);
  place1Manual(15, 'l', 'l');

  BalanceArm('C');
  Backward_60(2);
  SetBack(25, 175, 'R');
  SetBack(25, 175);
  Forward_60(3, 'L');
  Forward_40(2.2);
  SetFront(25, 150, 'L');
  place1Manual(5, 'r', 'r');
}

void Mission_4() {
  BalanceArm('A');
  spinDegree(-90);
  Forward_40(2.2);
  SetFront(25, 175, 'R');
  Forward_60(2, 'R');
  Forward_60(4.2, 'L');
  Backward_60(1, 'R');
  Backward_60(1, 'R');
  Forward_60(1, 'L');
  Forward_60(2, 'L');
  Forward_60(3);
}