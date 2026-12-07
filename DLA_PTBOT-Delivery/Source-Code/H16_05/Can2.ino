void Can2() {
  PickManualT(5);
  StockIN('l');
  KC(); lift(2);
  turnDegreeBack(90, 1);
  spinDegree(90);
  MoveBlock60(1,'L');
  sb(80,'R');
  placeCan1ManualT(5,'r','r');

  KA(); lift(2);
  spinDegree(90);
  BackBlock60(0.8);
  sb(125,'L');
  PickManualT(0);
  KC(); lift(2);
  spinDegree(90);
  MoveBlock60(0.8);
  sf(135,'L');
  placeCan1ManualT(5,'r','l');

  BackBlock60(1,'R');
  MoveBlock60(1,'R');
  BackBlock60(2);
  sb(125,'L');
  placeCan1ManualT(5,'l','l');
  StockOut('l');
  placeCan1ManualT(5,'l','c');
}

void Block2_1() {
  //-----------------------
  KA();

  spinDegree(90);
  BackBlock60(2.8);
  sb(135,'L');

  pickcan(5,2);
  //---------------
  // KA();

  // BackBlock60(0.8);
  // sb(140, 'L');
  // BackBlock60(1.8);
  // sb(135, 'L');

  // autoPickCan(0);
  // stock();
}

void Block2_2() {
  //-----------------------
  KC();

  spinDegree(90);
  MoveBlock60(1,'L');
  BackBlock60(2);
  sb(135,'L');

  autoPlaceCan(10);
  //---------------
  // KC();

  // spinDegree(90);
  // MoveBlock60(1, 'L');
  // BackBlock60(1.8);
  // sb(140, 'L');

  // autoPlaceCan(15);delay(600);
}
