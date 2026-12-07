void Operation() {
  Mission_1();
  Mission_2();

  Mission_3();

  Mission_4();
  Mission_5();
}
// moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 1, 3, 1, 0);
// 0 หน้า                 1 ถอย
//  0.5                   1000 - 1500
//   1                    2000

void Mission_1() {
  moveStraightPID_Encoder(0, Fix_direction(), 30, 6000, 3, 1, 0);
  Move_untilline_SetUpbody(400);
  moveStraightPID_Encoder(1, Fix_direction(), 30, 2000, 3, 1, 0);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 2000, 3, 1, 0);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 2000, 3, 1, 0);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 1500, 3, 1, 0);
  dow_F();
}

void Mission_2() {
  moveStraightPID_Encoder(1, Fix_direction(), 30, 1500, 3, 1, 0);
  MoveBack_untilline_SetUpbody(400);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 2000, 3, 1, 0);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 4000, 3, 1, 0);
  Move_untilline_SetUpbody(400);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 1500, 3, 1, 0);
  dow_F();
}

void Mission_3() {
  moveStraightPID_Encoder(1, Fix_direction(), 30, 3500, 3, 1, 0);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 4000, 3, 1, 0);
  Move_untilline_SetUpbody(400);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 1500, 3, 1, 0);
  dow_F();
}

void Mission_4() {
  moveStraightPID_Encoder(1, Fix_direction(), 30, 1500, 3, 1, 0);
  MoveBack_untilline_SetUpbody(400);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 4000, 3, 1, 0);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 1500, 3, 1, 0);
  dow_F();
}

void Mission_5() {
  moveStraightPID_Encoder(1, Fix_direction(), 30, 3500, 3, 1, 0);
  turnByAngle_fix(90, 0);
  MoveBack_untilline_SetUpbody(400);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 6000, 3, 1, 0);
  Move_untilline_SetUpbody(400);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 30, 4000, 3, 1, 0);
}
