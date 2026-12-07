#include <puppybot6.h>


int selection_Encoder = 1;
#include "PuppyBotIMU.h"
#include "PuppyBotTurnPID.h"


int S0;
int S1;
int S2;
int S3;
int S4;
int i;
int h;
int can1;
int status_check;
int return_color;
int k;
int color;
int RED;
int RED2;
int can2;
int color2;
int GREEN;
int GREEN2;
int checkstate;
int BLUE;
int BLUE2;
int No_can;
int Encoder;
int Block1,Block2,Block3,Block4,return_color2;


void setup() {
  // S0 = (950 + 480) / 2;
  // S1 = (840 + 300) / 2;
  // S2 = (600 + 163) / 2;
  // S3 = (900 + 229) / 2;
  // S4 = (978 + 164) / 2;
  S0 = (930 + 310) / 2;
  S1 = (900 + 235) / 2;
  S2 = (950 + 250) / 2;
  S3 = (860 + 120) / 2;
  S4 = (978 + 164) / 2;
  Block1 = 2200;
  Block2 = 4800;
  Block3 = 7300;
  Block4 = 10000;
  delay(2000);
  puppybot6_setup();tft_.setRotation(3);// หมุนจอกลับหัว =1
  Serial.begin(115200);
  Serial.print("Runing.....4");
  delay(1000);
  set_data_for_turnDirection(1, 20, 45, 2, 0.8);
  Serial.println();
  init_encoder(1);  // encoder = M1
  
  servoRun(1,90);
  servoRun(2,90);
  // servoRun(3,70);
  // servoRun(4,70);
  
  wait_SW1();
  delay(200);
  p1();
  p2();
  p3();
  // servo_test();


// gripe_R();
// CheckColor();
// Gripecan_R_to_L();

// armUp_LOW();
// MoveUntil_distant_gripe();
// Upgripe_RL();
// CheckColor();
// CheckGreen_can();
// moveStraightSnapToNearest(1,20,1500,2,1,0);
// SetUpArm();
// armDonw_untillineBlack();delay(150);
// MoveBack_untilline_SetUpbody(370);
// MoveBack_untilline_SetUpbody(370);
// turnByAngle(90,0);
// armUp_LOW();
// Checkcolor_can1();
// Checkcolor_can2();

  // point1();
  // point2();
  // point3();


  // moveStraightSnapToNearest(0,50,2000,2,1,0); /// เดินหน้าใจโรเอนโค้ดแบบfixทิศทาง ////
  // Move_untilline_SetUpbody(600);  ///// เดินหน้าจนกว่าจะเจอเส้นตั้งตรง //////
  // moveStraightPID_Encoder(0, Fix_direction(), 25, 5000, 2, 1,0);
  // turnByAngle(90,0);     //////// เลี้ยวใจโร ( องศาที่ต้องการเลี้ยว,0=spin or 1=turn ) ////////////
  // armUp_HIGH();
  // armDonw_untillineBlack();
  // gripe_RL();
  // position_Yellow();
  // Put_position_Yellow();
  // MoveStraightDirection_Encoder(0, 0, 40, 3000, 2, 1, 0);  /////// เดินหน้าใจโรเอนโค้ดแบบ กำหนดทิศทาง 0,1,2,3   //////////
  // moveStraightPID_Encoder(0, Fix_direction(), 50, Block3, 3, 0.5, 0);
  // MoveUntil_distant(); ///////// เดินหน้าจนกว่าจะเจอแท่น ////////////


  // //motor(1,-50);motor(2,-50);motor(3,-50);motor(4,-50);motor(5,-50);motor(6,-50);
  // delay(1000);
  // motor(1,-100);motor(2,-100);motor(3,-100);motor(4,-100);motor(5,-100);motor(6,-100);
  // delay(1000);
  //  moveStraightPID_Encoder(0,180,20,3000,1,0,0.2,0,2);
  // moveStraightPID_Encoder(0,Fix_direction(),50,3000,1,0.0,2);
  // // delay(2000);
  // turnByAngle_fix(90,1);
  // moveStraightPID_Encoder(0,Fix_direction(),50,3000,1,0.0,2);
  // // delay(2000);
  // turnByAngle_fix(90,1);
  // moveStraightPID_Encoder(0,Fix_direction(),50,3000,1,0.0,2);
  // // delay(2000);
  // turnByAngle_fix(90,1);
  // moveStraightPID_Encoder(0,Fix_direction(),50,3000,1,0.0,2);
  // // delay(2000);
  // turnByAngle_fix(90,1);
  // moveStraightPID_Encoder(0,Fix_direction(),50,3000,1,0.0,2);
  // delay(2000);
  // turnByAngle_fix(90,1);
  // printNumber(50, 0, getYaw(), 2, ST7735_WHITE, ST7735_BLACK);
  // printNumber(50, 30, getOffsetYaw(), 2, ST7735_WHITE, ST7735_BLACK);
  // delay(200);
  // wait_SW1();
  // printNumber(0, 0, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  //  turnByAngle(1,90);
  // delay(300);
  // printNumber(0, 10, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  // turnByAngle(90);
  // delay(300);
  // printNumber(0, 20, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  // turnByAngle(90);
  // delay(300);
  // printNumber(0, 30, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  // turnByAngle(90);
  // delay(300);
  // printNumber(0, 40, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  // turnByAngle(-90);
  // delay(300);
  // printNumber(0, 50, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  // turnByAngle(-90);
  // delay(300);
  // printNumber(0, 60, getYaw(), 1, ST7735_WHITE, ST7735_BLACK);
  // turnByAngle(-180);
  // delay(300);
  // printNumber(0, 100, getYaw(), 2, ST7735_WHITE, ST7735_RED);
  // turnByAngle(180);
  // delay(1000);
  // turnByAngle(-270);
}

void loop() {
  // printText(0, 0, "TCS_1", 2, ST7735_WHITE, ST7735_RED);
  // printText(100, 0, "TCS_2", 2, ST7735_YELLOW, ST7735_RED);
  // printNumber(0, 20, Read_Color_TCS(0), 2, ST7735_WHITE, ST7735_RED);
  // printNumber(0, 40, Read_Color_TCS(1), 2, ST7735_BLUE, ST7735_GREEN);
  // printNumber(0, 60, Read_Color_TCS(2), 2, ST7735_WHITE, ST7735_BLUE);

  // printNumber(100, 20, Read_Color_TCS_B(0), 2, ST7735_YELLOW, ST7735_RED);
  // printNumber(100, 40, Read_Color_TCS_B(1), 2, ST7735_BLUE, ST7735_GREEN);
  // printNumber(100, 60, Read_Color_TCS_B(2), 2, ST7735_YELLOW, ST7735_BLUE);

  // printNumber(100, 100, offset_yaw_loop1, 2, ST7735_WHITE, ST7735_RED);
  //   delay(100);




  // motor(1,100);motor(2,100);motor(3,100);motor(4,100);motor(5,100);motor(6,100);

  // //motor(1,-50);motor(2,-50);motor(3,-50);motor(4,-50);motor(5,-50);motor(6,-50);
  // delay(1000);
  // motor(1,-100);motor(2,-100);motor(3,-100);motor(4,-100);motor(5,-100);motor(6,-100);
  // delay(1000);

  // Serial.print(sensor.readRangeSingleMillimeters());
  // Serial.print("  ");
  // Serial.println(yaw_loop1);
  // delay(100);
  // // const float WHEEL_DIAMETER_MM = 33.0;   // ขนาดวงล้อ
  // // const float PULSES_PER_REVOLUTION = 576.0; // จำนวน pulse ต่อรอบ
  // // const float DISTANCE_PER_PULSE = (PI * WHEEL_DIAMETER_MM) / PULSES_PER_REVOLUTION; // mm/pulse

  // // long encoderCount = get_pulse_Encoder();
  // // float distance_mm = get_pulse_Encoder() * 0.1736;
  ////////////****************************************************** Yaw  ** encoder 
  printText(0,0,"Yaw=",2,ST7735_WHITE);
  printNumber(100, 0, yaw_loop1, 2, ST7735_WHITE, ST7735_RED);
  printText(0,50,"Distace=",2,ST7735_WHITE);
  printNumber(100, 50, get_pulse_Encoder(1), 2, ST7735_WHITE, ST7735_RED);
  ////////////****************************************************** Yaw  ** encoder
  // printText(0,100,"Pluse=",2,ST7735_WHITE);
  // printNumber(100, 100, get_pulse_Encoder(), 2, ST7735_WHITE, ST7735_RED);
  // if(digitalRead(6) == 0){
  //   resetEncoder();
  //   // delay(1000);
  //   // MoveStraightDirection_Encoder(0,0,50,2500,1,0,0.2);
  // }
  // turnNorth();
  // delay(1000);
  // turnEast();
  // delay(1000);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void setup1(){
  delay(1000);
  initIMU();
  set_TCS_back();
  updateIMU_fine_offset_Yaw(200);
  offset_yaw_loop1 = getOffsetYaw();
}
void loop1(){
  yaw_loop1 = getYaw();
  Con_yaw_loop1 = getContinuousYaw();
  if(status_resetYaw == 1){
    status_resetYaw = 0;
    resetContinuousYaw();
  }
  TCS_R = Read_Color_TCS_B_Raw(0);
  TCS_G = Read_Color_TCS_B_Raw(1);
  TCS_B = Read_Color_TCS_B_Raw(2);
  TCS_T = Read_Color_TCS_B_Raw(3);
  TCS_L = Read_Color_TCS_B_Raw(4);
}
