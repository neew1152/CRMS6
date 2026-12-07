// SB: I125 O150
// SF: I175 O200
void Can1() {
  Block1_1();
  Block1_2();
  Block1_3();
}

void Block1_1() {
  KA();
  BackBlock60(1);
  sb(125, 'L');
  PickManual(0);

  KC();
  spinDegree(-90);
  BackBlock60(3);
  sb(125, 'R');
  placeCan1Manual(15, 'l', 'l');

  KC();
  sb(150, 'L');
  MoveBlock60(1, 'L');
  MoveBlock60(1, 'R');
  BackBlock60(1);
  sb(50, 'L');
  placeCan1Manual(5, 'r', 'c');
}

void Block1_2() {
  KA();
  spinDegree(90);
  MoveBlock60(1);
  sf(175, 'L');
  PickManual(5);

  KC();
  spinDegree(90);
  BackBlock60(1);
  sb(75, 'L');
  placeCan1Manual(5, 'r', 'r');

  KC();
  spinDegree(90);
  MoveBlock60(1);
  sf(175, 'L');
  BackBlock60(1);
  sb(125, 'R');
  MoveBlock60(1, 'R');
  BackBlock60(2);
  sb(150, 'L');
  placeCan1Manual(10, 'l', 'c');
}

void Block1_3() {
  KA();
  spinDegree(90);
  sb(125);
  MoveBlock60(1, 'L');
  PickManual(5);

  KC();
  spinDegree(90);
  BackBlock60(1);
  sb(100, 'L');
  placeCan1Manual(10, 'l', 'l');

  KC();
  spinDegree(90);
  MoveBlock60(2, 'L');
  BackBlock60(2);
  sb(125, 'R');
  placeCan1Manual(15, 'r', 'r');
}