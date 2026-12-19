// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 175, Out Block 200

void Experiment() {
  // LRC_051015();
  // Lab_1();
  // Lab_2();
  // Lab_3();
  // Lab_4();
}

void Lab_1() {
  KA();
  MoveBlock60(2.9, 'R');
  MoveBlock60(1.9, 'L');
  BackBlock60(0.9, 'L');
  MoveBlock60(1);
  sf(155, 'L');
  sb(165);
  MoveBlock60(0.9, 'L');
  MoveBlock60(4,'R');
  BackBlock60(2);
  sb(175,'R');
  FF(20,3000);
  sf(150,'L');
  PickManual(5);
  StockIN('r');

  KC();
  spinDegree(-90);
  lift(3);
  FF(20,3000);
  sf(225,'R');
  sb(175);
  MoveBlock60(0.9,'L');
  MoveBlock60(0.8);
  placeCan1Manual(5, 'l', 'c');

  KC();
  spinDegree(90);
  BackBlock60(0.7);
  sb(117,'L');
  PickManual(0);

  KC();
  spinDegree(90);
  MoveBlock60(0.8);
  sf(150,'L');
  placeCan1Manual(5, 'l', 'l');

  // Swap_can(0, 1);
  StockOut('r', 0);
  KC();
  BackBlock60(1,'R');
  MoveBlock60(1,'R');
  BackBlock60(2);
  sb(175,'L');
  placeCan2Manual(15, 's', 's');

  KA();
  spinDegree(90);
  MoveBlock60(1,'R');
  BackBlock60(1); delay(150);
  MoveBlock60(1,'L');
  MoveBlock60(1,'R');
  BackBlock60(1);
  sb(155,'L');
  sb(155);
  MoveBlock60(2);
  PickManual(5);

  KC();
  BackBlock60(2,'R');
  sb(155);
  MoveBlock60(1,'L');
  MoveBlock60(4);
  sf(265,'L');
  placeCan2Manual(10, 's', 's');

  //END
  KA();
  BackBlock60(1,'R');
  BackBlock60(1,'R');
  MoveBlock60(1,'R');
  BackBlock60(2);
  sb(155,'R');
  MoveBlock60(2.9);
}

void Lab_2() {
}

void Lab_3() {
}

void Lab_4() {
}

void LRC_051015() {
  // 2LR55
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  SetGround();
  place2Manual(5, 'l', 'r');

  STOP();  // 2LC510
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place2Manual(10, 'l', 'c');

  STOP();  // 2CR515
  PickManual(5);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place2Manual(15, 'c', 'r');

  STOP();  // 1LL05
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(5, 'l', 'l');

  STOP();  // 1LC010
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(10, 'l', 'c');

  STOP();  // 1RR015
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(15, 'r', 'r');

  STOP();  // 1RC015
  PickManual(0);
  SetBack(25, 100, 'R');
  Forward_60(1);
  SetFront(25, 200, 'L');
  place1Manual(15, 'r', 'c');
}