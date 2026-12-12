// SB: I125 O150 | ±50
// SF: I175 O200

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  KA();
  Backward_60(1, 'R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Backward_60(1);
  SetBack(25, 125, 'L');
  PickManual(5);

  KC();
  spinDegree(-90);
  Backward_60(3);
  SetBack(25, 125, 'R');
  SetBack(25, 200);
  Forward_60(1, 'L');
  place1Manual(15, 'l', 'c');

  KC();
  spinDegree(-90);
  Forward_60(1, 'R');
  SetBack(25, 75);
  Forward_60(1, 'L');
  Forward_60(1);
  place1Manual(5, 'r', 'c');
}

void Mission_2() {
}

void Mission_3() {
}

void Mission_4() {
}