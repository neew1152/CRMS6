void EndMission() {
  // STOP();
  retractArmIN();
  spinDegree(-90);
  sb(125);
  FF(20, 3100);
  sf(200, 'R');
  
  MoveBlock60(1.9, 'R');
  MoveBlock60(4);
  sf(200, 'r');
  MoveBlock60(0.9);
  sf(200, 'l');
  BackBlock60(0.9, 'R');
  sb(125);
  MoveBlock60(0.9, 'L');
  sb(125);
  MoveBlock60(1.9, 'L');
  MoveBlock60(2.9);
}

void EndMission2() {
  // delay(455);
  // lift(2);KA();
  // spinDegree(95);sb(135);
  
  // //
  // MoveBlock85(1,'L');
  // MoveBlock85(1,'R');
  // spinDegree(95);
  // BackBlock65(5.8);
  // sb(135,'L');

  // MoveBlock65(2.7,'R');
  // sb(25,135);

  // MoveBlock85(1.9);
}
