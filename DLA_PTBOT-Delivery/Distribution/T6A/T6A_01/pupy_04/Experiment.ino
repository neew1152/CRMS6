void Experiment() {
  // moveStraightPID_Encoder(0, Fix_direction(), 60, 1500, 3, 1, 0);
  // dow_F();

  // moveStraightPID_Encoder(1, Fix_direction(), 60, 4500, 3, 1, 0);
  // dow_B();

  Lab_1();
  Lab_2();
  Lab_3();
  Lab_4();
  // Lab_5();

  // wat_SW1();
  // Move_untilline_SetUpbody(400);
  // wait_SW1();
  // MoveBack_untilline_SetUpbody(400);
}

// moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 1, 3, 1, 0);
// 0 หน้า                 1 ถอย
//  0.5                   1000 - 1500
//   1                    2000
//   2                    4000
//   3                    6000

void Lab_1() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 6250, 3, 1, 0);
  delay(500);
  turnByAngle_fix(90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 5500, 3, 1, 0);
  dow_F();
}

void Lab_2() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 3000, 3, 1, 0);
  delay(500);
  turnByAngle_fix(90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1850, 3, 1, 0);
  delay(500);
  turnByAngle_fix(-90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 3250, 3, 1, 0);
  dow_F();
}

void Lab_3() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 800, 3, 1, 0);
  delay(500);
  turnByAngle_fix(90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1800, 3, 1, 0);
  delay(500);
  turnByAngle_fix(-90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1100, 3, 1, 0);
  dow_F();
}

void Lab_4() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 2800, 3, 1, 0);
  delay(500);
  turnByAngle_fix(90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1900, 3, 1, 0);
  delay(500);
  turnByAngle_fix(-90, 0);
  delay(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 3300, 3, 1, 0);
  dow_F();
}

void Lab_5() {

}