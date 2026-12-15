void Can2() {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  STOP();
  // KA(); lift(2);
  // PickManual(5);
  // PickManual(5);
  StockIN('r');
  STOP();
  StockOut('r');
  // MoveBlock40(2.8);
  // spinDegree(90);

  // PickManual(5);
  // Swap_can('l','r');
}