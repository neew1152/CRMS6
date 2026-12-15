void Can1() {
  KA();
  FF(20,3000);
  sf(205,'R');
  sb(175);
  MoveBlock60(2,'R');
  PickManual(5);
  StockIN('a');

  KA();
  BackBlock60(0.9,'R');
  BackBlock60(1); delay(200);
  MoveBlock60(1,'L');
  BackBlock60(0.7);
  sb(165,'L');
  PickManual(5);

  KC();
  spinDegree(90);
  sb(165);
  MoveBlock60(2,'R');
  MoveBlock60(0.9,'R');
  MoveBlock60(0.9,'L');
  sb(165,'R');  
  placeCan1Manual(5, 'l', 'l');
  StockOut('l');

  KC();
  spinDegree(90);
  BackBlock60(0.7);
  sb(165,'L');
  placeCan2Manual(10, 'l', 'r');
  StockOut('r');

  KC();
  spinDegree(90);
  MoveBlock60(0.7);
  sf(165,'R');
  MoveBlock60(0.7);
  placeCan1Manual(15, 'r', 'r');

  KA();
  spinDegree(90);
  BackBlock60(1.8);
  sb(175,'L');
  sb(175);
  MoveBlock60(0.9);
  PickManual(0);

  KC();
  BackBlock60(0.7);  
  sb(175,'R');
  MoveBlock60(2,'L');
  placeCan1Manual(15, 'l', 'l');

  KC();
  BackBlock60(1,'R');
  sb(165,'R');
  placeCan1Manual(5, 'r', 'r');

  KA();
  BackBlock60(1,'R');
  BackBlock60(0.7);
  sb(165,'R');
  FF(20,3000);
  lift(0);
}