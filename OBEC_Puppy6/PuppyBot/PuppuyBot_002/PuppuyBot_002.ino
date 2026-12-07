#include <puppybot.h>
#include "pio_encoder.h"


PioEncoder encoder(27);

#ifndef I2C_ADDR
#define I2C_ADDR 0x69
#endif

#include "PuppyBotIMU.h"
#include "PuppyBotTurnPID.h"

int Ref0;
int Ref1;
int Ref2;
int Ref3;
int Ref4;
int Ref5;
int Speed;
int Block_1;
int Block_2;
int Block_3;
int Block_4;
int Block_5;
int j;
int RED;
int BLUE;
int GREEN;
int notthing;
int return_color;
int color;
void setup() {
  Speed = 60;
  Block_1 = 2100;
  Block_2 = 4000;
  Block_3 = 6000;
  Block_4 = 8000;
  Block_5 = 10000;
  Ref0 = (570 + 175) / 2;
  Ref1 = (719 + 265) / 2;
  Ref2 = (510 + 120) / 2;
  Ref3 = (830 + 220) / 2;
  Ref4 = (964 + 770) / 2;
  Ref5 = (949 + 256) / 2;
  Set_Mode_Gyro = 1;
  puppybot_setup();
  tft_.setRotation(3);
  Serial.begin(115200);
  Serial.print("Runing.....");
  // delay(1000);
  encoder.begin(); //--DO NOT FORGET TO UNCOMMENT!!!!!
  initIMU(); 
  Serial.println(getOffsetYaw());
  // printnumber(0, 100, encoder(), 2, ST77XX_WHITE, ST77XX_RED);
  updateIMU_fine_offset_Yaw(200);


                          //error,min,max,KP,KD//
  set_data_for_turnDirection (1,35,90,2.4,3.2);  /* เซ็ต PID การเลี้ยวแบบ gyro*/

  /*เซ็ต เซอร์โวล */
  servoRun(1,50);
  servoRun(2,150);
  servoRun(3,90);
  servoRun(4,90);

 /*กด สวิตซ์ 1 เพื่อเริ่มทำงาน*/

  /*
  up = 180
  right = 270
  down 0, 360
  left = 90
  */

  wait_SW1();
  init_encoder();
  Op();

/* เอาฟังก์ชั่นที่ต้องการให้ทำงานใส่ต่อจากบรรทัดนี้*/

                            /*เทสการทำงานเบื้องต้น*/ 

  // Green_and_WhiteCradleUP();                         /*แขนจับขึ้นแท่นสีเขียวหรือสีขาว*/
  // MoveGyro_untilsensor_distant(650,0,0,20,1,0.5);    /*เดินหน้าใจโรเลือกทิศจนกว่าจะเจอระยะเซนเซอร์วัดระยะ*/
  // armdonw_andGripeUp();                              /*แขนลงจับทั้งสองฝั่งและแขนจับขึ้น*/
  // moveStraightSnapToNearest(1,20,1500,1,0,0.5,0);    /*ถอยหลังแบบล็อคมุมโดยไม่ต้องเลือกทิศ*/
  // Green_and_WhiteCradleDonw();                       /*แขนจับลงสีเขียวหรือสีขาว*/
  // turnByAngle_fix(0,-90);                            /*เลี้ยวสปินแบบล็อคมุมแต่ไม่ต้องเลือกทิศทางแต่กำหนด องศาเพื่อกำหนดให้เลี้ยวซ้ายหรือขวา +ขวา -ซ้าย*/

  // moveStraightSnapToNearest(0, 60, 2100*2, 1.0, 0.2, 1.0, 1); //2block
  // turnByAngle_fix(0, 90);//right
  // moveStraightSnapToNearest(0, 60, 2100, 1.0, 0.2, 1.0, 1);//1block
  // turnByAngle_fix(0,-90);//left
  // MoveFW_untilline_chack(500);//inline
  // MoveFW_untilline_chack(600);//outline
  // MoveBW_untilline_chack(500);//inline
  // MoveBW_untilline_chack(600);//outline
  // armUp_pass();
  // armUp();
  // delay(1000);
  // armDonw_pass();
  // armDonw();
  // Gripe_Both();
  // delay(500);
  // SetBack(400);
  // turnByAngle_fix(0, -90);
  // armUp_delay();
  // moveStraightSonarr(15,600,200); //speed , distant sonar , encoder forward
  // Gripe_Both();
  // armUp();
  // ao();delay(500);
  // BB(25,2000);armDonw();
  // delay(500);
  // turnByAngle_fix(0, 90);
  // SetBack(500);
  // FF(25,2000);
  // SetFront(500);
  // turnByAngle_fix(0, -90);
  // armUp_pass();
  // armUp();
  // armUp_delay(150); // def (150)
  // moveStraightSonarr(20,600,200); //speed , distant sonar , encoder forward
  // Put_Both();
  // delay(500);
  // BB(25,2000);
  // armDonw_pass();
  // armDonw_pass();
  // armDonw();

  // Gripe_Left();
  //

  // armUp_delay();
  // Put_Both();
  // armDonw();

            // /* เทสมือจับขึ้นลงจับปล่อย */
  // RedCradleUP();
  // RedCradleDonw();
  // YellowCradleUP();
  // YellowCradleDonw();
  // GreenCradleUP();
  // GreenCradleDonw();
  // Gripe_Both();
  // readyPut_both();
  // YellowCradleUP();
  // Putboth_shake();
  // YellowCradleDonw();
  // Gripe_Right();
  // GreenCradleUP();
  // changecan_Right_to_Left();
  // changecan_Left_to_Right();
  // readyPut_middle_Right();
  // PutMiddle_Right();
  // Right_hand_dodge();
  // readyPut_middle_Left();
  // PutMiddle_Left();
  // arm_Setup_Both();
}



void loop() {
  // const float WHEEL_DIAMETER_MM = 33.0;   // ขนาดวงล้อ
  // const float PULSES_PER_REVOLUTION = 576.0; // จำนวน pulse ต่อรอบ
  // const float DISTANCE_PER_PULSE = (PI * WHEEL_DIAMETER_MM) / PULSES_PER_REVOLUTION; // mm/pulse

 /*อ่านค่าสี*/
  // tft_.fillScreen(0x0);
  // printText(0, 0, String("TCS"), 2, 0x7c0);
  // printText(0, 30, ((String("R=")+String((Read_Color_TCS(0))))), 2, 0xf800);
  // printText(0, 60, ((String("G=")+String((Read_Color_TCS(1))))), 2, 0x4c0);
  // printText(0, 90, ((String("B=")+String((Read_Color_TCS(2))))), 2, 0x333f);
  // printText(60, 50, ((String("N=")+String((Read_Color_TCS(3))))), 2, 0xffff);
  // delay(200);

/* อ่านค่าเอนโค้ดเดอร์+ใจโร*/
  long encoderCount = get_pulse_Encoder();
  float distance_mm = get_pulse_Encoder() * 0.1736;
  printText(0,0,"Yaw=",2,ST77XX_WHITE);
  printnumber(100, 0, getYaw(), 2, ST77XX_WHITE, ST77XX_RED);
  printText(0,50,"Distace=",2,ST77XX_WHITE);
  printnumber(100, 50, distance_mm, 2, ST77XX_WHITE, ST77XX_RED);
  printText(0,100,"Pluse=",2,ST77XX_WHITE);
  printnumber(100, 100, encoderCount , 2, ST77XX_WHITE, ST77XX_RED);


  // if(digitalRead(6) == 0){
    // encoder.getCount();
    // delay(1000);
    // MoveStraightDirection_Encoder(0,0,50,2500,1,0,0.2);
  // }
  // turnNorth();
  // delay(1000);
  // turnEast();
  // delay(1000);
}