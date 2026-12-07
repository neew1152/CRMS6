void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
  Mission_5();
}

//                   0 หน้า | 1 ถอย                 cph 4750
//                                                 1750
// moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
//                                                 4400
//                                                 6500
//                                                 8600
//                                                 10700
//                                                 13250

void Mission_1() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(375);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 40, 4750, 3, 1, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1725, 3, 1, 1);
  dow_F();
}

void Mission_2() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1400, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250 + 1600, 3, 1, 1);
  dow_F();
}

void Mission_3() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 2250 + 1500, 3, 1, 1);
  MoveBack_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(375);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1650, 3, 1, 1);
  dow_F();
}

void Mission_4() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1500, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2150, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4500, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4250, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1575, 3, 1, 1);
  dow_B();
}

void Mission_5() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1500, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(375);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(-90, 0);
  MoveBack_untilline_SetUpbody(375);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  Move_untilline_SetUpbody(250);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 40, 4700, 3, 1, 0);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2150, 3, 1, 1);
  Move_untilline_SetUpbody(350);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6550, 3, 1, 1);
}
