void Can1() {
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
}