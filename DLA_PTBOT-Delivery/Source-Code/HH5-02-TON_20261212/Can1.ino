/*
  MoveBlock60(1);  // เดิน 1 ช่อง
  MoveBlock60(2);  // เดิน 2 ช่อง
  MoveBlock60(3);  // เดิน 3 ช่อง
  MoveBlock60(4.1);  // เดินขึ้นสะพาน
  MoveBlock40(?);  // เดินตะเกียบ

  BackBlock60(1);  // ถอย 1 ช่อง
  BackBlock60(2);  // ถอย 2 ช่อง
  BackBlock60(3);  // ถอย 3 ช่อง
  BackBlock60(4.1);  // ถอยขึ้นสะพาน
  BackBlock40(?);  // ถอยตะเกียบ

  spinDegree(-90); // เลี้ยวซ้าย
  spinDegree(90); // เลี้ยวขวา
  spinDegree(-180); // เลี้ยวซ้ายกลับหลังหัน
  spinDegree(180); // เลี้ยวขวากลับหลังหัน

  sf(220);             // เช็ตหน้าตรง เมื่อเจอเส้นดำ จะถอยออกจากเส้นดำ
  sf(220, 'L');        // เช็ตหน้าตรง เจอเส้นดำ จะถอยเดินจากเส้นดำ พร้อมเลี้ยว

  sb(220);             // เช็ตหลังตรง เมื่อเจอเส้นดำ จะถอยเดินจากเส้นดำ
  sb(220, 'L');        // เช็ตหลังตรง เจอเส้นดำ จะถอยเดินจากเส้นดำ พร้อมเลี้ยว
  
//////////////////////////////////////////////////////////////////////////////////
  PickManual(5);  //   หยิบกระป๋องจากแท่น
  PickManual(0);  //   หยิบกระป๋องจากแท่นพื้น

  placeCan1Manual(5, 'l', 'r');  //   วางกระป๋องสูง 5 ซม.
  placeCan1Manual(10, 'l', 'r'); //   วางกระป๋องสูง 10 ซม.
  placeCan1Manual(14, 'l', 'r'); //   วางกระป๋องสูง 15 ซม.

  placeCan2Manual(5, 'l', 'r');  //   วางกระป๋องคู่สูง 5 ซม.
  placeCan2Manual(10, 'l', 'r');  //   วางกระป๋องคู่สูง 10 ซม.
  placeCan2Manual(14, 'l', 'r');  //   วางกระป๋องคู่สูง 15 ซม.

  StockINv2('l');    //   เก็บกระป๋องซ้าย
  StockINv2('r');    //   เก็บกระป๋องขวา
  StockINv2('a');    //   เก็บกระป๋องคู่

  StockOutv2('l');    //   เอากระป๋องซ้าย
  StockOutv2('r');    //   เอากระป๋องขวา
  StockOutv2('a');    //   เอากระป๋องคู่

 //////////////////////////////////////////////////
  retractArmIN();        //    พับแขนเข้าตัว
  SetWall();             //    กางแขนหลบกำแพง
  retractArmIN_Setup();  //    พับแขนเข้าตัว (ป้องกันมือสั่น)
  retractArmIN_Can();    //    พับแขนเข้าตัว (ป้องกันมือสั่นและกระป๋องสั่น)   
  extendArm();           //    กางแขนท่าเตรียมหยิบ
  ResetCan();            //    วางกระป๋องบนพื้นและหยิบใหม่
  STOP();                //    หยุด
  swap_Can1('l', 'r');   //    สลับจากซ้ายไปขวา
  swap_Can1('r', 'l');   //    สลับจากขวาไปซ้าย
  swap_Can2();           //    สลับกระป๋องคู่(test info can't noy use now)

*/

void Can1() {
  MoveBlock60(2.9, 'R');
  MoveBlock60(2);
  sf(220, 'R');
  MoveBlock60(1, 'R');
  MoveBlock60(1);
  sf(220, 'L');
  sb(220);
  MoveBlock60(1);
  PickManual(0);
  BB(10, 200);
  StockINv2('a');
  // FF(10, 200);
  retractArmIN_Setup();
  spinDegree(90);
  sf(220);
  BackBlock60(4.1);
  BackBlock60(1.8);
  sb(220, 'L');
  PickManual(5);
  retractArmIN_Can();
  spinDegree(90);
  sb(220);
  MoveBlock60(1, 'R');
  BackBlock60(1);
  MoveBlock60(1, 'L');
  MoveBlock60(1, 'R');
  BackBlock60(1);
  sb(220, 'L');
   sb(220);   
  MoveBlock60(2);
  placeCan1Manual(15, 'l', 'c');
  delay(100);
  StockOutv2('l');
  placeCan1Manual(15, 'l', 'l');
}