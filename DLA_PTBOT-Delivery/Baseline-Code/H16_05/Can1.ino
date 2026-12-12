// I:125 O:150
void Can1() {
  Block1_1();
  Block1_2();
}
void Block1_1() {
  // KA();
  // BackBlock60(3);
  // sb(150, 'R');
  // BackBlock60(2, 'R');
  // BackBlock60(1, 'L');
  // MoveBlock60(1, 'L');
  // sb(100);
  // MoveBlock60(1, 'L');
  // sb(125);
  // MoveBlock60(4, 'R');
  // BackBlock60(2);
  // sb(125, 'R');
  // MoveBlock60(1);
  PickManualT(5, pick_can_distance);
}

void Block1_2() {
  KC();
  BackBlock60(1);
  sb(150, 'L');
  sb(100);
  MoveBlock60(1, 'L');
  MoveBlock60(1);
  placeCan2ManualT(5, 'l', 'r');
}

void Test5() {
  setStandPlace('g', 'y', 'r');
  autoPickCan(5);
  stock();
  delay(100);
  SetBack(25, 50, 'R');

  autoPlaceCan(5);
}
void Test10() {
  setStandPlace('g', 'y', 'r');
  autoPickCan(5);
  stock();
  SetBack(25, 160, 'L');
  autoPlaceCan(10);
}
void Test15() {
  setStandPlace('g', 'y', 'r');
  autoPickCan(5);
  stock();
  SetBack(25, 160, 'L');
  autoPlaceCan(15);
}