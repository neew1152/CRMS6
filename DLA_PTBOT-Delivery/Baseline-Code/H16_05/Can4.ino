void Can4() {
  // lift(2);
  // KA();

  // sb(130,'L');sb(130);
  // MoveBlock60(0.9);
  // autoPlaceCan(15);

  // EndMission2();
}
void Retry1()
{
  count_pick=1;
  
  KA();
  
  BackBlock80(2.8);
  sb(130,'L');
  sb(120);
  MoveBlock80(1.9,'L');
  BackBlock60(0.9,'L');
  //
  MoveBlock60(0.9);
  sf(180,'L');
  sb(160);
  //
  MoveBlock60(1,'R');
  sf(180);
  BackBlock60(4.1,'L');
  
  BackBlock80(1.8);

  //pick
  sb(120,'L');

  BackBlock80(1.8);
  sb(145,'R');

  pickcan(5,2);
  stock();
  
  Block2_2();
  Block3_1();Block3_2();
  EndMission(); //unnescessary
}

void Retry2()
{
  count_pick=2;
  KA();
  
  BackBlock80(2.8);
  sb(130,'L');
  sb(120);
  MoveBlock80(1.9,'L');
  BackBlock60(0.9,'L');
  //
  MoveBlock60(0.9);
  sf(180,'L');
  sb(160);
  //
  MoveBlock60(1,'R');
  sf(180);
  BackBlock60(6);
  sb(130,'L');

  pickcan(5,3);
  stock();

  Block3_2();
  EndMission(); //unnescessary
}

void FullMap(){
  Block1_1();Block1_2();
  // Block2_1();Block2_2();
  // Block3_1();Block3_2();

  // EndMission(); //unnescessary
}