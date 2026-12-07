// 1B = 2000
// 0.5 = 1000

void p7() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0); // 0 เดินหน้า 60 ระยะ 2000
  Move_untilline_SetUpbody(500);
  turnByAngle(90, 0); // ขวา
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000, 3, 1, 0); // 0 เดินหน้า 60 ระยะ 2000
  Move_untilline_SetUpbody(500);
  turnByAngle(90, 0); // ขวา
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000, 3, 1, 0); // 0 เดินหน้า 60 ระยะ 2000
  Move_untilline_SetUpbody(500);
  turnByAngle(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000, 3, 1, 0); // 0 เดินหน้า 60 ระยะ 2000
  Move_untilline_SetUpbody(500);
  turnByAngle(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0); // 0 เดินหน้า 60 ระยะ 2000
  Move_untilline_SetUpbody(300);
  turnByAngle(-90, 0);
  MoveBack_untilline_SetUpbody(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 3, 3, 1, 0);
}

void p6() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0); // 0 เดินหน้า 60 ระยะ 2000
  Move_untilline_SetUpbody(500);
  turnByAngle(90, 0); // ขวา
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1800, 3, 1, 0);
  Move_untilline_SetUpbody(500);
  turnByAngle(-90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0);
  Move_untilline_SetUpbody(500);
  turnByAngle(-90, 0);
  MoveBack_untilline_SetUpbody(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0);
  turnByAngle(90, 0); // ขวา
}

void p5() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 3250, 3, 1, 0);  // 1 ถอยหลัง 60 ระยะ 500
  turnByAngle(90, 0); // ขวา
  MoveBack_untilline_SetUpbody(500);
}

void p4() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0);
  Move_untilline_SetUpbody(1);
  dow_F();
}

void p3() {
  Move_untilline_SetUpbody(500);  //จูนหน้า  ระยะถอย 500
  turnByAngle(-90, 0);
  MoveBack_untilline_SetUpbody(500);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0); //0 เดินหน้า 60 ระยะ 2000*1
  turnByAngle(90, 0);
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 1, 3, 1, 0); //0 เดินหน้า 60 ระยะ 2000*1
  Move_untilline_SetUpbody(500);
  turnByAngle(90, 0);
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1100, 3, 1, 0);  //1 ถอยหลัง 60 ระยะ 500
  dow_B();
}

void p2() {
  moveStraightPID_Encoder(1, Fix_direction(), 60, 2000 * 2, 3, 1, 0);  //1 ถอยหลัง 60 ระยะ 2000*2
  MoveBack_untilline_SetUpbody(500 + 200);                             // จูนหลัง
  turnByAngle(90, 0);                                                  //ขวา 90  *** จะถอยหลังเดินให้ระวัง องศา หมุน จะอิงทิศจากด้านหน้า หุ่นฯ
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 1, 3, 1, 0);  //0 เดินหน้า 60 ระยะ 2000*1
  Move_untilline_SetUpbody(500);                                       //จูนหน้า  ระยะถอย 500
  turnByAngle(90, 0);                                                  //ขวา 90
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0);  //0 เดินหน้า 60 ระยะ 2000*2
  Move_untilline_SetUpbody(500);                                       //จูนหน้า  ระยะถอย 500
  turnByAngle(90, 0);                                                  //ขวา 90
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0);  //0 เดินหน้า 60 ระยะ 2000*2
  Move_untilline_SetUpbody(450);                                       //จูนหน้า  ระยะถอย 450
  turnByAngle(-90, 0);                                                 // ซ้าย 90
  moveStraightPID_Encoder(1, Fix_direction(), 60, 500, 3, 1, 0);       //1 ถอยหลัง 60 ระยะ 500
  dow_B();
}
void p1() {
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 3, 3, 1, 0);     //0 เดินหน้า 60 ระยะ 2000*3
  Move_untilline_SetUpbody(500);                                          //จูนหน้า  ระยะถอย 500
  turnByAngle(90, 0);                                                     //ขวา 90
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 2, 3, 1, 0);     //0 เดินหน้า 60 ระยะ 2000*2
  turnByAngle(90, 0);                                                     //ขวา 90
  moveStraightPID_Encoder(0, Fix_direction(), 60, 1800, 3, 1, 0);         //0 เดินหน้า 60 ระยะ 1900
  turnByAngle(90, 0);                                                     //ขวา 90
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 * 1, 3, 1, 0);     //0 เดินหน้า 60 ระยะ 2000*1
  Move_untilline_SetUpbody(500);                                          //จูนหน้า
  turnByAngle(-90, 0);                                                    // ซ้าย 90
  MoveBack_untilline_SetUpbody(500);                                      // จูนหลัง
  moveStraightPID_Encoder(0, Fix_direction(), 60, 2000 + 1500, 3, 1, 0);  //0 เดินหน้า 60 ระยะ 2000+1500
  dow_F();                                                                // ปล่อยลูกบาต หน้า
  moveStraightPID_Encoder(1, Fix_direction(), 60, 1100, 3, 1, 0);         //1 ถอยหลัง 60 ระยะ 1100
  //****************************************************************************************
  turnByAngle(90, 0);  //ขวา 90  *** จะถอยหลังเดินให้ระวัง องศา หมุน จะอิงทิศจากด้านหน้า หุ่นฯ
}
void p11() {
  // turnByAngle(90,0); //ขวา 90
  // turnByAngle(-90,0); // ซ้าย 90
  //turnByAngle_fix(int turnAngle, int condition)
  // turnByAngle_fix(90,0);
  //moveStraightPID_Encoder
  // (int Movedirection, 0= เดินหน้า
  // float targetYaw_straight, int speedBase, int target_encoder, float kp_straight, float kd_straight, int Slow)
  //  moveStraightPID_Encoder(0, Fix_direction(), 40, Block1*2, 3,1, 0);
  //  turnByAngle(90,0);
  // Move_untilline_SetUpbody(600);
  // delay(200);
  // MoveBack_untilline_SetUpbody(600);
}
void point1() {
  // MoveStraightDirection_Encoder(0, 0, 50, Block3, 3, 0.5, 0);
  // turnByAngle(90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block2, 3, 1, 0);
  // turnByAngle(90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block1, 3,1, 0);
  // turnByAngle(90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block1, 3,1, 0);
  // turnByAngle(-90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block1, 3,1, 0);
  // turnByAngle(-90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block4, 3,1, 0 );
  // turnByAngle(90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block1, 3,1, 0 );
  // Move_untilline_SetUpbody(600);
  // turnByAngle(90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 40, Block2+500, 3,1, 0);
  // turnByAngle(90,0);
  // Move_untilline_SetUpbody(600);
  // turnByAngle(-90,0);
  // SetUpArm();
  // armUp_LOW();
  // MoveUntil_distant_gripe();
  // Upgripe_RL();

  // CheckGreen_can();

  // moveStraightPID_Encoder(1, Fix_direction(), 40, Block1, 3,1, 0);
  // armDonw_untillineBlack();
  // SetUpArm();
  // moveStraightPID_Encoder(1, Fix_direction(), 40, Block2, 3,1, 0);
  // MoveBack_untilline_SetUpbody(400);
  // turnByAngle(90,0);
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block3, 3,1, 0);
  // armdodge_RL();
  // Move_untilline_SetUpbody(600);
  // turnByAngle(90,0);
  // SetUpArm();
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block1+500, 3,1, 0);
  // turnByAngle(90,0);
  // Move_untilline_SetUpbody(600);
  // turnByAngle(-90,0);
  // armUp_LOW();

  // Checkcolor_can1();

  // Checkcolor_can2();
}