void Can1() {
  KA();
  MoveBlock60(2.9, 'R');
  MoveBlock60(2, 'L');
  BackBlock60(1, 'L');
  MoveBlock60(1);
  sf(245, 'L');
  sb(165);
  MoveBlock60(1, 'R');
  BackBlock60(2, 'L');
  BackBlock60(2);
  sb(190, 'L');
  FF(20, 3000);
  sf(180, 'R');
  sb(150);
  sb(170);
  MoveBlock60(1, 'L');
  MoveBlock60(0.8);
  PickManual(5);

  KC();
  spinDegree(90);
  BackBlock60(1, 'R');
  BackBlock60(1);
  delay(200);
  MoveBlock60(1, 'L');
  sb(135);
  MoveBlock60(1, 'R');
  MoveBlock60(1, 'L');
  MoveBlock60(0.925, 'R');
  placeCan2Manual(10, 's', 's');

  KA();
  BackBlock60(0.8,'L');
  sb(170, 'R');
  BackBlock60(1);
  sb(170, 'L');
  PickManual(0);

  KC();
  spinDegree(90);
  MoveBlock60(1, 'L');
  sb(170);
  placeCan2Manual(5, 's', 's');

  KA();
  spinDegree(90);
  MoveBlock60(1, 'R');
  BackBlock60(0.8);
  sb(175, 'L');
  sb(170);
  MoveBlock60(2);
  PickManual(5);

  KC();
  BackBlock60(2);
  sb(175, 'R');
  MoveBlock60(2);
  spinDegree(180);
  BackBlock60(0.8);
  sb(175, 'R');
  lift(3);
  FF(20, 3000);
  lift(2);
  sf(180, 'L');
  MoveBlock60(2, 'R');
  MoveBlock60(2);
  sf(245, 'L');
  placeCan2Manual(15, 's', 's');

  //END
  KA();
  lift(0);
  BackBlock60(1, 'R');
  BackBlock60(1, 'R');
  MoveBlock60(0.8, 'R');
  BackBlock60(2);
  sb(175, 'R');
  MoveBlock60(2.7);
}