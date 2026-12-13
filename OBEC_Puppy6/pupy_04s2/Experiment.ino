void Experiment() {
  Lab_1();
  Lab_2();
  Lab_3();
  Lab_4();
  Lab_5();
}

//                   0 หน้า | 1 ถอย
// moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
//                                                 4400
//                                                 6500
//                                                 8600
//                                                 10700

void Lab_1() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(350);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 40, 4750, 3, 1, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1750, 3, 1, 1);
  Move_untilline_SetUpbody(0);
  dow_F();
}

void Lab_2() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1400, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250 + 1500, 3, 1, 1);
  Move_untilline_SetUpbody(0);
  dow_F();
}

void Lab_3() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 2250 + 1500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1650, 3, 1, 1);
  Move_untilline_SetUpbody(0);
  dow_F();
}

void Lab_4() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1500, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2150, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4250, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1600, 3, 1, 1);
  MoveBack_untilline_SetUpbody(0);
  dow_B();
}

void Lab_5() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1600, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(375);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(-90, 0);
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