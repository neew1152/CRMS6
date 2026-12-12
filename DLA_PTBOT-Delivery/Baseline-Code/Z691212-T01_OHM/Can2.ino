void Can2() {
  // STOP();
  swap_Can('r', 'l');
  StockINv2('l');
  retractArmIN();
  BackBlock60(1.7);
  sb(125, 'r');
  MoveBlock60(1.9, 'r');
  MoveBlock60(1, 'r');
  BackBlock60(0.9);
  sb(150, 'l');
  PickManual(5);
  retractArmIN_Can();
  sb(125, 'r');
  MoveBlock60(1);
  sf(200, 'l');
  placeCan1Manual(10, 'r', 'c');
  StockOutv2('r');
  placeCan1Manual(10, 'r', 'r');
  retractArmIN_Can();
}