void Can3() {
  KA();
  MoveBlock60(2.9, 'R');
  MoveBlock60(1.9, 'L');
  BackBlock60(0.9, 'L');
  MoveBlock60(1);
  sf(155, 'L');
  sb(165);
  MoveBlock60(0.9, 'L');
  MoveBlock60(4, 'R');
  BackBlock60(2);
  sb(175, 'R');
  FF(20, 3000);
  sf(150, 'L');
  PickManual(5);
  StockIN('r');

  KC();
  spinDegree(-90);
  lift(3);
  FF(20, 3000);
  sf(225, 'R');
  sb(175);
  MoveBlock60(0.9, 'L');
  MoveBlock60(0.8);
  placeCan1Manual(5, 'l', 'c');

  KC();
  spinDegree(90);
  BackBlock60(0.7);
  sb(117, 'L');
  PickManual(0);

  KC();
  spinDegree(90);
  MoveBlock60(0.8);
  sf(150, 'L');
  placeCan1Manual(5, 'l', 'l');

  Swap_can(0, 1);
  StockOut('r', 0);
  KC();
  BackBlock60(1, 'R');
  MoveBlock60(1, 'R');
  BackBlock60(2);
  sb(175, 'L');
  placeCan2Manual(15, 's', 's');

  KA();
  spinDegree(90);
  MoveBlock60(1, 'R');
  BackBlock60(1);
  delay(150);
  MoveBlock60(1, 'L');
  MoveBlock60(1, 'R');
  BackBlock60(1);
  sb(155, 'L');
  sb(155);
  MoveBlock60(2);
  PickManual(5);

  KC();
  BackBlock60(2, 'R');
  sb(155);
  MoveBlock60(1, 'L');
  MoveBlock60(4);
  sf(265, 'L');
  placeCan2Manual(10, 's', 's');

  //END
  KA();
  BackBlock60(1, 'R');
  BackBlock60(1, 'R');
  MoveBlock60(1, 'R');
  BackBlock60(2);
  sb(155, 'R');
  MoveBlock60(2.9);
}