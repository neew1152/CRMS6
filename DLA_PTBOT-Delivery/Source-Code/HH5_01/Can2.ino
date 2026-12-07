void Can2() {
  MoveBlock60(0.7);
  sf(150, 'L');
  PickManualT(0);
  spinDegree(90);
  BackBlock60(0.7);
  sb(100, 'L');
  // StockIN('l');
  placeCan1ManualT(5, 'l', 'l');

  BackBlock60(1, 'R');
  sb(100, 'R');
  placeCan1ManualT(15, 'r', 'r');
  spinDegree(-90);
  sb(100);
  PickManualT(5);

  spinDegree(-90);
  MoveBlock60(1, 'R');
  sb(115, 'L');
  placeCan1ManualT(5, 'r', 'r');
  spinDegree(90);
  sb(125);
  MoveBlock60(2);
  sb(125, 'R');
  placeCan1ManualT(10, 'l', 'c');
  BackBlock60(0.7);
  sb(125, 'L');
  PickManualT(5);
  spinDegree(90);
  MoveBlock60(1);
  placeCan1ManualT(10, 'r', 'r');
  spinDegree(-90);
  BackBlock60(1.8);
  sb(125,'R');
  MoveBlock60(1);
  placeCan1ManualT(15, 'l', 'l');
}