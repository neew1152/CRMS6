void Can2() {
  KA();
  MoveBlock60(2, 'R');
  MoveBlock60(2);
  sf(255, 'L');
  BackBlock60(0.9, 'R');
  BackBlock60(1, 'R');
  MoveBlock60(0.9, 'R');
  BackBlock60(2);
  sb(185, 'R');
  sb(150);
  MoveBlock60(2);
  PickManual(5);
  StockIN('r');

  KC();
  BackBlock60(1.9,'L');
  MoveBlock60(1.9,'L');
  BackBlock60(0.9,'L');
  MoveBlock60(1);
  sf(255,'L');
  sb(175);
  MoveBlock60(1,'R');
  BackBlock60(2,'L');
  BackBlock60(2);
  sb(175,'L');
  lift(3);
  FF(20,3000);
  lift(2);
  sf(180,'R');
  MoveBlock60(0.9,'L');
  MoveBlock60(0.9,'R');
  BackBlock60(0.8);
  sb(175,'L');
  placeCan1Manual(5, 'l', 'c');

  KA();
  spinDegree(90);
  MoveBlock60(0.8);
  sf(180,'L');
  PickManual(0);
  StockIN('l');

  KC();
  BackBlock60(1);
  sb(175,'L');
  BackBlock60(1,'L');
  BackBlock60(2);
  sb(155,'L');
  Swap_can('r', 'l'); delay(100);
  StockOut('r', 0);
  placeCan2Manual(15, 's', 's');

  KA();
  spinDegree(90);
  sb(175);
  MoveBlock60(1,'R');
  BackBlock60(1); delay(200);
  MoveBlock60(1,'L');
  MoveBlock60(1,'R');
  BackBlock60(1);
  sb(175,'L');
  sb(175);
  MoveBlock60(2);
  PickManual(5);

  KC();
  BackBlock60(2);
  sb(175,'R');
  sb(175);
  MoveBlock60(2,'R');
  MoveBlock60(1,'R');
  BackBlock60(1);
  sb(175,'L');
  placeCan1Manual(5, 'l', 'l');
  StockOut('l', 0);

  KC();
  spinDegree(90);
  sb(175);
  MoveBlock60(1,'R');
  MoveBlock60(1,'L');
  BackBlock60(1);
  sb(175,'R');
  lift(3);
  FF(20,3000);
  lift(2);
  sf(180,'L');
  MoveBlock60(2,'R');
  MoveBlock60(2);
  sf(280,'L');
  placeCan2Manual(10, 's', 's');

  //END
  KA();
  spinDegree(90);
  BackBlock60(2,'L');
  BackBlock60(2);
}