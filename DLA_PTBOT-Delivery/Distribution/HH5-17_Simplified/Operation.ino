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
  Forward_60(1);
  SetFront(25, 175, 'L');
  Forward_60(1);
  SetFront(25, 175, 'L');
  PickManual(0);
 
  BalanceArm('C');
  Backward_60(1, 'R');
  SetBack(25, 125);
  Forward_60(1, 'R');
}

void Mission_2() {
}

void Mission_3() {
}

void Mission_4() {
}