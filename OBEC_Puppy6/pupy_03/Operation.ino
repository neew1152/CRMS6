void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
  Mission_5();
}

//                   0 หน้า | 1 ถอย
//                                                 1750
// moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
//                                                 4400
//                                                 6500
//                                                 8600
//                                                 10700
//                                                 13250

void Mission_1() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 2250, 3, 1, 1);
  MoveBack_untilline_SetUpbody(350);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(350);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(1, Fix_direction(), 60, 2250, 3, 1, 1);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 13250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1750, 3, 1, 1);
  dow_F();
}

void Mission_2() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1750, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1750, 3, 1, 1);
  dow_F();
}

void Mission_3() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 5000, 3, 1, 1);
  dow_B();
}

void Mission_4() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1750, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1750, 3, 1, 1);
  dow_F();
}

void Mission_5() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1750, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
}
