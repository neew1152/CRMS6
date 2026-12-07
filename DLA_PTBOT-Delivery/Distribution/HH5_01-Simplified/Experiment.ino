// SB: I125 O150  50-75
// SF: I175 O200

void Can2() {
  // LRC_051015();
  Block2_1();
  STOP();
  Block2_2();
  STOP();
  Block2_3();
  STOP();
  Block2_4();
}

void Block2_1() {
  KA();
  MoveBlock60(1);
  sf(175, 'L');
  MoveBlock60(1);
  sf(175, 'L');
  PickManual(5);

  KC();
  BackBlock60(1, 'R');
  MoveBlock60(1, 'R');
  BackBlock60(2);
  sb(175, 'L');
  placeCan1Manual(5, 'l', 'c');

  KC();
  spinDegree(90);
  MoveBlock60(2, 'L');
  BackBlock60(2);
  sb(125, 'L');
  BackBlock60(2);
  sb(150, 'R');
  placeCan1Manual(15, 'r', 'r');
}

void Block2_2() {
  KA();
  spinDegree(-90);
  MoveBlock60(2);
  sf(200, 'R');
  sb(125);
  MoveBlock60(1, 'R');
  PickManual(5);

  KC();
  spinDegree(-90);
  BackBlock60(1);
  sb(125, 'L');
  BackBlock60(2);
  sb(150, 'R');
  placeCan1Manual(15, 'l', 'l');

  KC();
  spinDegree(-90);
  MoveBlock60(2);
  sf(200, 'R');
  sb(125);
  MoveBlock60(2, 'R');
  BackBlock60(2);
  sb(50);
  MoveBlock60(2, 'L');
  placeCan1Manual(10, 'r', 'c');
}

void Block2_3() {
  KA();
  spinDegree(90);
  MoveBlock60(1, 'R');
  BackBlock60(1);
  sb(125, 'L');
  PickManual(0);

  KC();
  spinDegree(90);
  MoveBlock60(1, 'L');
  BackBlock60(2);
  sb(125, 'L');
  placeCan1Manual(5, 'l', 'l');

  KC();
  spinDegree(90);
  sb(75);
  MoveBlock60(1, 'L');
  placeCan1Manual(10, 'r', 'r');
}

void Block2_4() {
  KA();
  sb(125, 'R');
  MoveBlock60(1, 'R');
  MoveBlock60(1, 'R');
  MoveBlock60(1, 'R');
  BackBlock60(1);
  sb(125, 'R');
  BackBlock60(1);
}

void LRC_051015() {
  // 2LR55
  PickManual(5);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan2Manual(5, 'l', 'r');

  STOP();  // 2LC510
  PickManual(5);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan2Manual(10, 'l', 'c');

  STOP();  // 2CR515
  PickManual(5);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan2Manual(15, 'c', 'r');

  STOP();  // 1LL05
  PickManual(0);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan1Manual(5, 'l', 'l');

  STOP();  // 1LC010
  PickManual(0);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan1Manual(10, 'l', 'c');

  STOP();  // 1RR015
  PickManual(0);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan1Manual(15, 'r', 'r');

  STOP();  // 1RC015
  PickManual(0);
  sb(100, 'R');
  MoveBlock60(1);
  sf(200, 'L');
  placeCan1Manual(15, 'r', 'c');
}