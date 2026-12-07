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
  MoveBack_untilline_SetUpbody(375);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 10700, 3, 1, 1);
  Move_untilline_SetUpbody(375);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1500, 3, 1, 1);
  dow_F();
}

void Lab_2() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1500, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1500, 3, 1, 1);
  dow_F();
}

void Lab_3() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 5000, 3, 1, 1);
  dow_B();
}

void Lab_4() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 8600, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);

  moveStraightPID_Encoder(1, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1500, 3, 1, 1);
  dow_F();
}

void Lab_5() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 4400, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
  turnByAngle_fix(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6500, 3, 1, 1);
  turnByAngle_fix(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2250, 3, 1, 1);
}