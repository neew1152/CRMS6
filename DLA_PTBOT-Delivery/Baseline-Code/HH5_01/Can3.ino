void Can3() {
  KA();
  lift(2);

  MoveBlock60(3, 'L');
  BackBlock60(1.85, 'R');
  BackBlock60(1, 'L');
  MoveBlock60(0.85, 'L');
  MoveBlock60(0.9, 'L');
  sb(175,'R');
  PickManualT(5);

  KC();
  lift(2);
  spinDegree(90);
  sf(200);
  BackBlock60(4.2,'R');
  turnDegreeFront(90, 1);
  spinDegree(90);
  BackBlock60(0.7);
  sb(100,'L');
  placeCan2ManualT(15, 'l', 'r');
}