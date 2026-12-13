void Can3() {
}

void Block3_1() {
  lift(2);KA();

  spinDegree(90);
  sb(125);
  MoveBlock60(1,'L');

  autoPickCan(0);
  stock();
  //-----------------------
  // lift(2);KA();

  // spinDegree(90);
  // turnDegreeFront(90);
  // spinDegree(90);
  // sb(130);

  // MoveBlock80(1,'L');
  // MoveBlock80(1,'R');
  // spinDegree(90);
  // BackBlock60(0.8);
  // sb(130,'L');

  // //
  // MoveBlock40(2.7,'R');
  // sb(130,'R');
  // //
  // BackBlock60(4);
  // sb(140,'R');

  // BackBlock80(2);
  // sb(130,'L');
  // sb(95);
  // //
  // MoveBlock80(2,'R');
  // BackBlock60(0.8);
  // sb(130,'R');

  // BackBlock60(0.8);
  // sb(130,'L');
  // sb(140);
  // pickcan(5,3);
  // stock();
  //----------------------
  // lift(2);KA();

  // spinDegree(90);
  // sb(100);
  // MoveBlock60(1, 'L');

  // autoPickCan(5);
  // stock();
}

void Block3_2() {
  KC();

  spinDegree(90);
  MoveBlock60(1,'R');
  turnDegreeFront(90, 1);
  spinDegree(-90);
  sb(65,'R');

  autoPlaceCan(5);
  //-----------------------
  // KC();

  // spinDegree(90);
  // sb(130);

  // MoveBlock80(1,'L');
  // ///
  // sb(130);

  // MoveBlock80(1,'R');
  // MoveBlock80(1,'L');
  // spinDegree(-90);

  // BackBlock60(0.8);
  // //
  // sb(130,'R');
  // sb(130);

  // MoveBlock80(2,'L');
  // sb(130);
  // MoveBlock60(4.1,'L');
  // sb(120,'R');
  // MoveBlock40(2.6,'L');
  // MoveBlock80(1,'L');
  // spinDegree(-90);
  // BackBlock60(1,'R');

  // BackBlock60(0.8);
  // sb(130,'L');

  // BackBlock60(0.8);
  // sb(130,'R');

  // autoPlaceCan(5);
  //---------------
  // KC();

  // sb(100, 'R');
  // MoveBlock60(1,'L');
  // BackBlock60(2);
  // sb(45, 'R');

  // autoPlaceCan(5);
}
