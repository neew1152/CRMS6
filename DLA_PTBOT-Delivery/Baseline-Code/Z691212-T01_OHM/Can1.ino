void Can1() {
  // KA();lift(2);
  // turnDegreeFront(-90, 1);
  // MoveBlock60(1,'R');
  // BackBlock60(0.7);
  // sb(125,'L');
  // PickManual(5);
  // StockIN('r');

  // KC(); lift(2);
  // MoveBlock60(1);
  // spinDegree(180);
  // BackBlock60(1.8);
  // sb(125,'R');
  // sb(150);
  // MoveBlock60(1,'L');
  // placeCan1Manual(15, 'l', 'c');

  // KC(); lift(2);
  // spinDegree(90);
  // MoveBlock60(1,'L');
  // PickManual(5);
  // StockIN('l');

  // sb(125,'L');
  // MoveBlock60(2,'R');
  // turnDegreeFront(-90, 1);
  // placeCan1Manual(5, 'r', 'c');
  // StockOut('r'); delay(600);
  // placeCan1Manual(5, 'r', 'r');

  // spinDegree(90);
  // BackBlock60(0.7);
  // sb(125,'L');
  // sb(125);
  // PickManual(0);

  // KC(); lift(2);
  // spinDegree(90);
  // MoveBlock60(1,'L');
  // turnDegreeBack(90, 1);
  // spinDegree(90);
  // sb(150);
  // MoveBlock60(1,'L');
  // sb(100);
  // placeCan1Manual(15, 'l', 'l');
  // StockOut('l');

  // KC(); lift(2);
  // spinDegree(90);
  // turnDegreeBack(90,1);
  // BackBlock60(1,'L');
  // BackBlock60(1,'L');
  // sb(100);
  // placeCan2Manual(10, 'l', 'r  ');

  MoveBlock60(2.5);
  SetWall();
  sf(200, 'r');
  retractArmIN();   
  MoveBlock60(1.8);
  spinDegree_slow(90);
  MoveBlock60(0.9, 'r');
  MoveBlock60(1, 'l');
  sb(125);
  MoveBlock60(0.9, 'l');
  sb(150, 'r');
  PickManual(0);
  
  StockINv2('a');
  retractArmIN();
  spinDegree_slow(-90);
  sb(125);
  MoveBlock60(5);
  spinDegree_slow(-90);
  
  BackBlock60(1);
  MoveBlock60(1);

  sf(200, 'l');
  sb(125, 'l');
  PickManual(5);
  retractArmIN_Can();
  MoveBlock60(0.2);
  spinDegree_slow(90);
  sb(125);
  MoveBlock60(1.9);
  spinDegree_slow(90);
  BackBlock60(0.9);
  sb(125, 'l');
  MoveBlock60(1.6);
  ResetCan();
  placeCan1Manual(15, 'l', 'c');
  StockOutv2('l');
  ResetCan();
  placeCan1Manual(15, 'l', 'l');
}