// #### Foward (FF) ------------------
// Chunk || speed || timer
//   1   ||   40  ||  750
//   2   ||   40  ||  1250
//   3   ||   40  ||  1750
//-----------------------
// #### Backward (BB) ---------------
// Chunk || speed || timer
//   1   ||   40  ||  700 (old val 850)
//   2   ||   40  ||  1200
//   3   ||   40  ||  1700
//-----------------------
// #### SetFront (FF)
// speed || timer
//   25  ||  425 (+ 25 on can implementation pre-highway)
//-----------------------
// #### SetBack (BB)
// speed || timer
//   25  ||  440 (-50 on can implementation)
//-----------------------
// #### Highway (FF)
// speed || timer
//   25  ||  2350 (BB filler)
//-----------------------
// #### Highway (BB)
// speed || timer
//   25  ||  2300
//-----------------------
// #### Chopsticks (FF)
// speed || timer
//   20  ||  3100
//-----------------------


void Operation(){
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}
void Mission_1(){
  setAngleOffset();
  current_degree = 0;
  FowardChunkAt40Speed(3);
  sfw(400,'R');
  FowardChunkAt40Speed(2);
  // lift(4);
  sf(400,'L');
  // lift(2);
  BackwardChunkAt40Speed(1 - 0.05,'L');
  FowardChunkAt40Speed(1);
  sf(425,'L');
  FowardChunkAt40Speed(1,'R');
  sf(425);
  delay(300);
  sf(425,'L');
  motorTimeDegree(15,375);
  pickCanRehydrated(0);
  stabilizeArm();
  motorTimeDegree(-15,450);
  spinDegree(90);
  sf(425);
  BackwardChunkAt40Speed(4.4,'R');
  BackwardChunkAt40Speed(1);
  sb(440,'L');
  FowardChunkAt40Speed(2);
  placeCan1_J(15,'l','c');
  stabilizeArm();
  BackwardChunkAt40Speed(2,'R');
  sb(440);
  FowardChunkAt40Speed(2,'R');
  FowardChunkAt40Speed(1,'R');
  sf(425,'L');
  placeCan1_J(10,'r','c');

  KeepArm();

}
void Mission_2(){
  spinDegree(-90);
  FowardChunkAt40Speed(1);
  delay(300);
  sfw(400 - 50,'R');
  sb(440);
  pickCanRehydrated(5);
  stabilizeArm();
  sb(440,'R');
  FowardChunkAt40Speed(1);
  sf(425,'L');
  placeCan1_J(10,'r','r');
  stabilizeArm();
  spinDegree(90);
  sf(425,'R');
  FowardChunkAt40Speed(1,'L');
  BackwardChunkAt40Speed(1.05,'R');
  sb(440);
  // STOP();
  FF(20, 3100);
  // STOP();
  sf(425,'L');
  placeCan1_J(5,'l','c');

  KeepArm();
}
void Mission_3(){
  spinDegree(-90);
  sb(440);
  FF(20,3100);
  sf(425,'R');
  FowardChunkAt40Speed(2.15,'R');
  BackwardChunkAt40Speed(2);
  sb(440);
  motorStop();
  delay(500);
  sb(440,'L');
  pickCanRehydrated(5);
  stabilizeArm();
  spinDegree(90);
  sb(440);
  FowardChunkAt40Speed(2,'R');
  FowardChunkAt40Speed(2.15,'L');
  sb(440);
  FF(20,3100);
  sf(425,'L');
  placeCan1_J(5,'r','r');
  stabilizeArm();
  spinDegree(-90);
  sb(440);
  FF(20,3100);
  sf(440,'R');
  FowardChunkAt40Speed(3);
  delay(500);
  sfw(440,'R');
  FowardChunkAt40Speed(2);
  placeCan1_J(15,'l','l');

  KeepArm();
}
void Mission_4(){
  // get checkpoint
  BackwardChunkAt40Speed(2,'R');
  sb(440);
  FowardChunkAt40Speed(1,'R');
  FowardChunkAt40Speed(1,'R');
  sb(440);
  FowardChunkAt40Speed(1);
  delay(300);
  BackwardChunkAt40Speed(1);
  sb(440,'R');
  FowardChunkAt40Speed(1);
  //
  FowardChunkAt40Speed(4.2);
  sf(425,'R');
  FowardChunkAt40Speed(1,'L');
  BackwardChunkAt40Speed(1 - 0.1,'R');
  // lift(4);
  FowardChunkAt40Speed(1 - 0.2,'L');
  // lift(2);
  sb(440);
  FowardChunkAt40Speed(2,'L');
  FowardChunkAt40Speed(3);
}
/* -- Archives
  BB(40,700);
  // SetBack(25,515,'L');
  spinDegree(90);
  BB(40,0);
  SetBack(25,515,'R');
  FF(40,800);


  BB(40,850);
  SetBack(25,515,'L');
  FF(40,1400);
  spinDegree(90);
  BB(40,1250);
  SetBack(25,515,'L');

  // BB(40, 2400);
  // spinDegree(90);
  // FF(40,800);
  // spinDegree(90);
  // FF(40,800);
  // spinDegree(90);
  // BB(40,700);
  // SetBack(25,485, 'L');
  // pickCanRehydrated(0,NO_SWITCH_LR);
  // SetBack(25,475, 'R');
  // FF(40,800);
  // SetFront(25,400,' L');
  // placeCan1_J(5,SonarDis, 'l', 'c');

  // BB(40,700);
  // SetBack(25,485);
  // spinDegree(-90);
  // BB(40,700);
  // spinDegree(-90);
  // BB(40,1250);
  // SetBack(25,515,'L');
  // placeCan1_J(10, SonarDis, 'r', 'c');
  // STOP();

  // FF(15,200);
  // spinDegree(90);
  // FF(40,1400);
  // spinDegree(-90);
  // BB(40,1250);
  // SetBack(25,435,'R');
  // FF(40,800);
  // pickCanRehydrated(5,NO_SWITCH_LR);
  // STOP();
  // BB(40,700);
  // // SetBack(25,515,'L');
  // spinDegree(-90);
  // FF(40,800);
  // spinDegree(-90);
  // FF(40,800);
  // spinDegree(90);
  // SetFront(25,515,'L');
  // placeCan1_J(10,SonarDis, 'r', 'r');
  // BB(40,700);
  // spinDegree(-90);
  // BB(40,700);
  // spinDegree(-90);
  // BB(40,1250);
  // SetBack(25,565,'L');
  // placeCan1_J(10,SonarDis,'l', 'l');
*/