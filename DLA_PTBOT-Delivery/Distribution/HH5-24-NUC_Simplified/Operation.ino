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
  Backward_60(3);
  SetBack(25, 125, 'L');
  Forward_60(2);
  SetFront(25, 175, 'L');
  Backward_60(1, 'L');
  Forward_60(1);
  SetFront(25, 175, 'L');
  Forward_60(1, 'R');


}

void Mission_2() {
}

void Mission_3() {
}

void Mission_4() {
}