void RedCradleUP(){ /*แขนจับขึ้นแท่นสีแดง*/
  armUp_pass();
  armUp_pass();
  armUp();
}
void RedCradleDonw(){ /*แขนจับลงจากแท่นสีแดง*/
  armDonw_pass();
  armDonw_pass();
  armDonw();
}

void YellowCradleUP(){ /*แขนจับขึ้นแท่นสีเหลือง*/
  armUp_pass();
  armUp();
}
void YellowCradleDonw(){ /*แขนจับลงจากแท่นสีเหลือง*/
  armDonw_pass();
  armDonw();
}

void Green_and_WhiteCradleUP(){ /*แขนจับขึ้นแท่นสีเขียวและแท่นสีขาวได้*/
  armUp();
}

void Green_and_WhiteCradleDonw(){ /*แขนจับลงจากแท่นสีเขียวและแท่นสีขาวได้*/
  armDonw();
}
void armUp_delay(){ /*แขนขึ้นนับเวลา*/
  motor(3,  50);
  delay(150);
  motor(3,0);delay(300);
}
void armdonw_delay(){ /*แขนลงนับเวลา*/
  motor(3, -20);
  delay(150);
  motor(3,0);
}
void armdonw_andGripeUp(){ /*แขนลงจับและแขนขึ้น*/
  motor(3, -10);
  delay(400);
  motor(3,0);
  Gripe_Both();
  armUp_delay();
}
void armUp(){ /*มือขึ้นจนกว่าจะเจอแถบสีดำ*/
  motor(3,40);
  delay(50);
  motor(3,0);
  while ((ADC(4) > Ref4)){
    motor(3,40);
  }
  motor(3,0);delay(200);
}
void armUp_pass(){ /*มือขึ้นจนกว่าจะผ่านแถบสีดำ*/
  motor(3,  40);
  delay(130);
  while (true) {
    if ((ADC(4)) <= Ref4) {
      motor(3,0);break;
    } else {
      motor(3,  40);
    }
  }
  motor(3,  40);
  delay(60);
  motor(3,0);
}
void armDonw(){ /*มือลงจนกว่าจะเจอแถบสีดำ*/
  motor(3, -20);
  delay(100);
  while (true) {
    if ((ADC(4)) <= Ref4) {
      motor(3,0);break;
    } else {
      motor(3, -20);
    }
  }
  motor(3,0);delay(200);
}
void armDonw_pass(){ /*มือลงจนกว่าจะผ่านแถบสีดำ*/
  motor(3, -20);
  delay(100);
  while (true) {
    if ((ADC(4)) <= Ref4) {
      motor(3,0);break;
    } else {
      motor(3, -20);
    }
  }
  motor(3, -20);
  delay(50);
  motor(3,0);
}

void arm_Setup_Both(){ /*เซ็ตแขนจับให้ตรง*/
  ao();
  servoRun(1, 50);
  servoRun(2, 150);
  delay(50);
}
void arm_Setup_Right(){ /*เซ็ตแขนขวาให้ตรง*/
  ao();
  servoRun(1, 50);
  delay(50);
}
void arm_Setup_Left(){ /*เซ็ตแขนซ้ายให้ตรง*/
  ao();
  servoRun(2, 150);
  delay(50);
}

void Gripe_Both(){ /*จับกระป๋องทั้งสองฝั่ง*/
  ao();
  delay(100);
  servoRun(3, 150);
  servoRun(4, 150);
  delay(500);
}
void Gripe_Right(){ /*จับกระป๋องขวา*/
  ao();
  delay(100);
  servoRun(4, 150);
  delay(300);
}
void Gripe_Left(){ /*จับกระป๋องซ้าย*/
  ao();
  delay(100);
  servoRun(3, 150);
  delay(300);
}

void Put_Both(){ /*ปล่อยกระป๋องทั้งสองฝั่ง*/
    ao();
  delay(200);
  for(int i=150;i>=110;i--){servoRun(3,i);delay(20);servoRun(4,i);delay(20);}
  delay(500);
  servoRun(3, 90);
  servoRun(4, 90);
  delay(300);
}
void Put_Left(){ /*ปล่อยกระป๋องซ้าย*/
    ao();
  delay(200);
  for(int i=150;i>=110;i--){servoRun(3,i);delay(20);}
  delay(300);
  servoRun(3, 90);
  delay(100);
  

}
void Put_Right(){ /*ปล่อยกระป๋องขวา*/
    ao();
  delay(200);
  for(int i=150;i>=110;i--){servoRun(4,i);delay(20);}
  delay(300);
  servoRun(4, 90);
  delay(100);
  servoRun(4, 120);
}


void readyPut_both(){ /*แขนเอียงพร้อมวางทั้งสองฝั่ง*/
  ao();
  servoRun(1, 55);
  servoRun(2, 140);
  delay(300);
}
void readyPut_Left(){ /*แขนเอียงพร้อมวางซ้าย*/
  ao();
  servoRun(1, 55);
  delay(300);
}
void readyPut_Right(){ /*แขนเอียงพร้อมวางขวา*/
  ao();
  servoRun(2, 140);
  delay(300);
}

void readyPut_middle_Left(){ /*แขนเอียงพร้อมวางตรงกลางซ้าย*/
  ao();
  servoRun(1, 25);
  delay(300);
}
void readyPut_middle_Right(){ /*แขนเอียงพร้อมวางตรงกลางขวา*/
  ao();
  servoRun(2, 165);
  delay(300);
}

void shake_LeftMiddle(){ /* เขย่ากระป๋องซ้ายกลาง*/
    for (j = 25; j >= 10; j--) {
    servoRun(1, j);
    delay(20);
  }
  delay(50);
  for (j = 10; j <= 30; j++) {
    servoRun(1, j);
    delay(20);
  }
  delay(50);
  for (j = 30; j >= 25; j--) {
    servoRun(1, j);
    delay(20);
  }
}

void shake_Left(){ /*เขย่ากระป๋องซ้าย*/
    for (j = 55; j <= 60; j++) {
    servoRun(1, j);
    delay(20);
  }
  delay(50);
  for (j = 60; j >= 50; j--) {
    servoRun(1, j);
    delay(20);
  }
  delay(50);
  for (j = 50; j <= 55; j++) {
    servoRun(1, j);
    delay(20);
  }
}

void shake_Right(){ /*เขย่าขวา*/
    for (j = 140; j <= 145; j++) {
    servoRun(2, j);
    delay(20);
  }
  delay(50);
  for (j = 145; j >= 135; j--) {
    servoRun(2, j);
    delay(20);
  }
  delay(50);
  for (j = 135; j <= 140; j++) {
    servoRun(2, j);
    delay(20);
  }
}


void shake_RightMiddle(){ /*เขย่าขวากลาง*/
    for (j = 165; j <= 170; j++) {
    servoRun(2, j);
    delay(20);
  }
  delay(50);
  for (j = 170; j >= 160; j--) {
    servoRun(2, j);
    delay(20);
  }
  delay(50);
  for (j = 160; j <= 165; j++) {
    servoRun(2, j);
    delay(20);
  }
}

void Putboth_shake(){
  motor(3, -10);
  delay(300);
  motor(3, 0);
  servoRun(3, 125);
  unsigned long loop_timer = millis();
  while (millis() - loop_timer < 500) {
    shake_Left();
    shake_Left();
    shake_Left();
    shake_Right();
    shake_Right();
    shake_Right();
  }
  ao();
  Put_Both();
}

void Putleft_shake(){ /*วางกระป๋องซ้ายเขย่าเข้าจุดเขียว*/
  motor(3, -10);
  delay(300);
  motor(3, 0);
  servoRun(3, 125);
  unsigned long loop_timer = millis();
  while (millis() - loop_timer < 500) {
    shake_Left();
    shake_Left();
    shake_Left();
  }
  ao();Put_Left();
}

void PutMiddle_Left(){ /*ปล่อยกระป๋องซ้ายเขย่าเข้าจุดเหลือง*/
    motor(3, -10);
  delay(300);
  motor(3, 0);
  servoRun(3, 125);
  unsigned long loop_timer = millis();
  while (millis() - loop_timer < 500) {
    shake_LeftMiddle();
    shake_LeftMiddle();
    shake_LeftMiddle();
  }
  ao();Put_Left();
}

void PutMiddle_Right(){ /*ปล่อยกระป๋องขวาเขย่าเข้าจุดเหลือง*/
  motor(3, -10);
  delay(300);
  motor(3, 0);
  servoRun(4, 120);
  unsigned long loop_timer = millis();
  while (millis() - loop_timer < 500) {
    shake_RightMiddle();
    shake_RightMiddle();
    shake_RightMiddle();
  }
  ao();Put_Right();
}
void Putright_shake(){ /*ปล่อยกระป๋องขวาเขย่าเข้าจุดแดง*/
    motor(3, -10);
  delay(300);
  motor(3, 0);
  servoRun(4, 120);
  unsigned long loop_timer = millis();
  while (millis() - loop_timer < 500) {
    shake_Right();
    shake_Right();
    shake_Right();
  }
  ao();Put_Right();
}

void changecan_Right_to_Left(){ /*ย้ายกระป๋องจากฝั้งขวาไปฝั่งซ้าย*/
  servoRun(3, 90);
  servoRun(1, 25);
  delay(250);
  servoRun(2, 175);
  delay(100);
  Gripe_Left();
  servoRun(4, 100);
  arm_Setup_Left();
  delay(200);
  arm_Setup_Right();
}
void changecan_Left_to_Right(){ /*ย้ายกระป๋องฝั่งซ้ายไปฝั่งขวา*/
  servoRun(4, 90);
  servoRun(2, 170);
  delay(250);
  servoRun(1, 25);
  delay(100);
  Gripe_Right();
  servoRun(3, 100);
  arm_Setup_Right();
  delay(200);
  arm_Setup_Left();
}

void SetFront(int encode){ /*เดินหน้าจนกว่าจะเจอเส้นตัดและทำการตั้งตรง*/
    while (((ADC(0)) >= Ref0) && ((ADC(1)) >= Ref1)) {
    motor(1, 20);
    motor(2, 20);
  }
  if ((ADC(0)) <= Ref0) {
    while ((ADC(1)) >= Ref1) {
      motor(1, 0);
      motor(2, 50);
    }
  } else if ((ADC(1)) <= Ref1) {
    while ((ADC(0)) >= Ref0) {
      motor(1, 50);
      motor(2, 0);
    }
  }
  Stopmove();
  delay(150);
  moveStraightSnapToNearest(1, 25, encode, 1.0, 0.2, 1.0, 1);
  delay(150);
  Stopmove();
}

void SetFront(int encode, char select){ /*เดินหน้าจนกว่าจะเจอเส้นตัดและทำการตั้งตรง*/
    while (((ADC(0)) >= Ref0) && ((ADC(1)) >= Ref1)) {
    motor(1, 20);
    motor(2, 20);
  }
  if ((ADC(0)) <= Ref0) {
    while ((ADC(1)) >= Ref1) {
      motor(1, 0);
      motor(2, 50);
    }
  } else if ((ADC(1)) <= Ref1) {
    while ((ADC(0)) >= Ref0) {
      motor(1, 50);
      motor(2, 0);
    }
  }
  Stopmove();
  delay(150);
  moveStraightSnapToNearest(1, 25, encode, 1.0, 0.2, 1.0, 1);
  delay(150);
  if(select=='R'){turnByAngle_fix(0,90);}
  if(select=='L'){turnByAngle_fix(0,-90);}
  delay(150);
  Stopmove();
}

void SetBack(int encode){ /*ถอยหลังจนกว่าจะเจอเส้นตัดและทำการตั้งตรง*/
    while (((ADC(2)) >= Ref2) && ((ADC(3)) >= Ref3)) {
    motor(1, -20);
    motor(2, -20);
  }
  if ((ADC(2)) <= Ref2) {
    while ((ADC(3)) >= Ref3) {
      motor(1, -0);
      motor(2, -50);
    }
  } else if ((ADC(3)) <= Ref3) {
    while ((ADC(2)) >= Ref2) {
      motor(1, -50);
      motor(2, -0);
    }
  }
  Stopmove();
  delay(150);
  moveStraightSnapToNearest(0, 25, encode, 1.0, 0.2, 1.0, 1);
  delay(150);
  Stopmove();
}

void SetBack(int encode, char select){ /*ถอยหลังจนกว่าจะเจอเส้นตัดและทำการตั้งตรง*/
    while (((ADC(2)) >= Ref2) && ((ADC(3)) >= Ref3)) {
    motor(1, -20);
    motor(2, -20);
  }
  if ((ADC(2)) <= Ref2) {
    while ((ADC(3)) >= Ref3) {
      motor(1, -0);
      motor(2, -50);
    }
  } else if ((ADC(3)) <= Ref3) {
    while ((ADC(2)) >= Ref2) {
      motor(1, -50);
      motor(2, -0);
    }
  }
  Stopmove();
  delay(150);
  moveStraightSnapToNearest(0, 25, encode, 1.0, 0.2, 1.0, 1);
  delay(150);
  if(select=='R'){turnByAngle_fix(0,90);}
  if(select=='L'){turnByAngle_fix(0,-90);}
  delay(150);
  Stopmove();
}

void moveStraightSonarr(int speedBase, int distant,int encoder) {
  int Slow = 0;
  int Movedirection = 0;
  float kp_straight = 1.0;
  float ki_straight = 0.2;
  float kd_straight = 1.0;

  for (int i = 0; i < 5; i++) updateContinuousYaw();

  float currentYaw = getContinuousYaw();   // อ่านมุมจริงจาก Gyro
  float snappedYaw = getClosestAngle(currentYaw); // หามุมเป้าหมายใกล้สุด เช่น 0, 90, ...

  int target_encoder = 10000000;
  long initialEncoderCount = get_pulse_Encoder();
  unsigned long startTime = millis();
  float integral_straight = 0, preverror_straight = 0;

  while (ADC(5) <= distant) {
    updateContinuousYaw();  //imu
    float current_Yaw = getContinuousYaw();  //imu
    float error_straight = normalizeAngle(snappedYaw - current_Yaw); //imu

    unsigned long now = millis(); //timer
    float deltaTime = max((now - startTime) / 1000.0, 0.001); //timer
    startTime = now; //timer

        integral_straight += error_straight * deltaTime; //timer+imu
        integral_straight = constrain(integral_straight, -50, 50);  //imu
        float derivative = (error_straight - preverror_straight) / deltaTime; //imu+timer
        float output = kp_straight * error_straight + ki_straight * integral_straight + kd_straight * derivative; //imu

        preverror_straight = error_straight;

        int rightSpeed;
        int leftSpeed;

        if(Slow == 1){
          float kp_encoder = 0.05;  
          long encoderMoved = abs(get_pulse_Encoder() - initialEncoderCount);
          long encoderError = target_encoder - encoderMoved;
          float speedReduction = encoderError * kp_encoder;
          speedReduction = constrain(speedReduction, 10, speedBase);

          rightSpeed = constrain(speedReduction - output, 0, 100);
          leftSpeed = constrain(speedReduction + output, 0, 100);
        }
        else{
          rightSpeed = constrain(speedBase - output, 0, 100);
          leftSpeed = constrain(speedBase + output, 0, 100);

        }

        if (Movedirection == 0) {  // เดินหน้า
            motor(1, leftSpeed);
            motor(2, rightSpeed);
            if(Set_Mode_Gyro == 0){
              motor(3, leftSpeed);
              motor(4, rightSpeed);
            }
            
        } else {  // ถอยหลัง
            motor(1, -rightSpeed);
            motor(2, -leftSpeed);
            if(Set_Mode_Gyro == 0){
              motor(3, -rightSpeed);
              motor(4, -leftSpeed);
            } 
        }
    }
    moveStraightSnapToNearest(0, speedBase, encoder, 1.0, 0.2, 1.0, 0); //2block
    ao(); delay(10);
    ao(); 
}



void check_color(){ /*ตรวจสอบค่าสี*/
  tft_.fillScreen(0x0);
  delay(100);
  return_color = 0;
  RED = (Read_Color_TCS(0));
  GREEN = (Read_Color_TCS(1));
  BLUE = (Read_Color_TCS(2));
  notthing = (Read_Color_TCS(3));
  delay(100);
  if (((RED >= 155) && (GREEN <= 80)) && (BLUE <= 80)) {
    return_color = 1;
    printnumber(50, 50, String("Red"), 3, 0xf800, 0xffff);} else if (((RED <= 90) && (GREEN >= 120)) && (BLUE <= 105)) {
    return_color = 2;
    printnumber(50, 50, String("Green"), 3, 0x4c0, 0xffff);} else if (((RED >= 130) && (GREEN >= 110)) && (BLUE <= 60)) {
    return_color = 3;
    printnumber(50, 50, String("Yellow"), 3, 0xffe0, 0xffff);} else if (notthing > 7000) {
    return_color = 4;
    printnumber(50, 50, String("notthing"), 2, 0x3186, 0xffff);}
  ao();
}

void Moveuntil_sensorDistant(){ /*เดินหน้าปกติจนกว่าเซนเซอร์วัดระยะจะเจอ*/
    while (true) {
    if ((ADC(5)) >= 650) {
      ao();
      break;
    } else {
      motor(1,20);motor(2,20);}
  }
  ao();
}
void FF(int Speed,int Encoder)
{  
  moveStraightSnapToNearest(0, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(50);
}
void BB(int Speed,int Encoder)
{
  moveStraightSnapToNearest(1, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(50);
}
void FF(int Speed,int Encoder,char select)
{  
  moveStraightSnapToNearest(0, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(200);
  if(select=='R'){turnByAngle_fix(0,90);}
  if(select=='L'){turnByAngle_fix(0,-90);}
  ao();delay(200);
}
void BB(int Speed,int Encoder,char select)
{
  moveStraightSnapToNearest(1, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(200);
  if(select=='R'){turnByAngle_fix(0,90);}
  if(select=='L'){turnByAngle_fix(0,-90);}
  ao();delay(200);
}
void Moveuntil_sensorDistant_Middle(){ /*เดินหน้าปกติจนกว่าเซนเซอร์วัดระยะจะเจอระยะปล่อยจุดกลาง*/
    while (true) {
    if ((ADC(5)) >= 700) {
      ao();
      break;
    } else {
      motor(1,20);motor(2,20);}
  }
  ao();
}

void checkcolor_and_Putcanfrist(){ /*เช็คสีกระป๋องแรกและทำเงื่อนไขวางกระป๋อง*/
  check_color();
  color = return_color;
  if (color == 3) {
    Left_hand_dodge();
    readyPut_middle_Right();
    Moveuntil_sensorDistant();
    PutMiddle_Right();
  } 
  else if (color == 2) {
    readyPut_middle_Right();
    Moveuntil_sensorDistant();
    Put_Right();
    moveStraightSnapToNearest(1,20,1500,1,0,0.5,0);
    changecan_Left_to_Right();
    Right_hand_dodge();
    readyPut_middle_Left();
    Moveuntil_sensorDistant();
    Gripe_Left();
    motor(3,40);
    delay(150);
    motor(3,0);
    readyPut_Left();
    Putleft_shake();
  } 
  else if (color == 1) {
    readyPut_Right();
    Left_hand_dodge();
    Moveuntil_sensorDistant();
    Putright_shake();
  }
}
void checkcolor_and_PutcanSecond(){ /*เช็คสีกระป๋องที่สองและทำเงื่อนไขวางกระป๋อง*/
  moveStraightSnapToNearest(1,20,1500,1,0,0.5,0);
  motor(3,40);
  delay(170);
  motor(3,0);
  check_color();
  color = return_color;
  if (color == 1) {
    readyPut_Right();
    Left_hand_dodge();
    Moveuntil_sensorDistant();
    Putright_shake();
  } 
  else if (color == 2) {
    changecan_Right_to_Left();
    readyPut_Left();
    Right_hand_dodge();
    Moveuntil_sensorDistant();
    Putleft_shake();
  } 
  else if (color == 3) {
    readyPut_middle_Right();
    Left_hand_dodge();
    Moveuntil_sensorDistant();
    PutMiddle_Right();
  } 
  else if (color == 4) {
    changecan_Left_to_Right();
  check_color();
  color = return_color;
    if (color == 1) {
    readyPut_Right();
    Left_hand_dodge();
    Moveuntil_sensorDistant();
    Putright_shake();
    } 
    else if (color == 2) {
    changecan_Right_to_Left();
    readyPut_Left();
    Right_hand_dodge();
    Moveuntil_sensorDistant();
    Putleft_shake();
    } 
    else if (color == 3) {
    readyPut_middle_Right();
    Left_hand_dodge();
    Moveuntil_sensorDistant();
    PutMiddle_Right();
    }
  }
}

void Left_hand_dodge(){/*มือจับซ้ายหลบแท่น*/
  servoRun(1, 110);
  delay(200);
}
void Right_hand_dodge(){/*มือจับขวาหลบแท่น*/
  servoRun(2, 90);
  delay(200);
}
void Stopmove(){ /*หยุด*/
  motor(1,0);
  motor(3,0);
  motor(2,0);
  motor(4,0);
}
