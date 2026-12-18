void Can1() {
  KA();
  MoveBlock60(2, 'R');
  BackBlock60(2);
  sb(175,'L');
  PickManual(0);
  StockIN('a');

  KA();
  spinDegree(90);
  sb(175);
  MoveBlock60(1,'R');
  BackBlock60(1); delay(200);
  MoveBlock60(1,'L');
  MoveBlock60(1,'R');
  MoveBlock60(1,'L');
  BackBlock60(2); delay(200);
  MoveBlock60(1,'L');
  BackBlock60(1);
  sb(175,'L');
  PickManual(5);

  KC();
  spinDegree(90);
  MoveBlock60(1,'R');
  MoveBlock60(1,'L');
  BackBlock60(1);
  sb(175,'R');
  lift(3);
  FF(20,3000);
  sf(180,'L');
  lift(2);
  placeCan1Manual(5, 'l', 'c');
  StockOut('l', 1);
  placeCan1Manual(5, 'l', 'l');

  KC();
  sb(200,'L');
  lift(3);
  FF(20,3000);
  sf(180,'L');
  lift(2);
  BackBlock60(2.8);
  sb(165,'L');
  placeCan1Manual(15, 'r', 'r');

  KA();
  spinDegree(90);
  sb(165);
  MoveBlock60(1,'L');
  MoveBlock60(3.9);
  sf(265,'L');
  PickManual(5);
  StockIN('l');
  Swap_can(0, 1);
  StockOut('r', 0);

  KC();
  BackBlock60(1);
  sb(175,'R');
  BackBlock60(1,'R');
  MoveBlock60(0.9,'R');
  BackBlock60(2);
  sb(175,'R');
  sb(175);
  MoveBlock60(2);
  placeCan2Manual(10, 's', 's');

  KC();
  BackBlock60(2);
  sb(175,'L');
  sb(175);
  MoveBlock60(2,'L');
  BackBlock60(1,'L');
  MoveBlock60(1,'L');
  sb(175);
  MoveBlock60(1,'L');
  MoveBlock60(4,'L');
  BackBlock60(0.9);
  sb(165,'L');
  StockOut('l', 0);
  delay(100);
  placeCan1Manual(15, 'l', 'l');

  //END
  spinDegree(90);
  sb(175);
  MoveBlock60(2.9);
}