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
//   25  ||  425 (+ 125 on can implementation pre-highway)
//-----------------------
// #### SetBack (BB)
// speed || timer
//   25  ||  440 (-50 on can implementation)
//-----------------------
// #### Highway (FF)
// speed || timer
//   25  ||  2400 (4.5 estimated chunks)
//-----------------------
// #### Highway (BB)
// speed || timer
//   25  ||  2400 (4.2 estimated chunks)
//-----------------------
// #### Highway (FF)
// speed || timer
//   20  ||  3250
//-----------------------


void Experiment(){
  Lab_01();
  Lab_02();
  Lab_03();
  Lab_04();
}
void Lab_01(){
  setAngleOffset();
  current_degree = 0;
  sb(440,'L');
  pickCanRehydrated(5);
}
void Lab_02(){
  sb(440);
  FowardChunkAt40Speed(4.2);
  STOP();
  setAngleOffset();
  current_degree = 0;
  sf(400);
  BackwardChunkAt40Speed(4.2);
}
void Lab_03(){

}
void Lab_04(){

}