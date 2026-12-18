#include <PTBOTAtomVX.h>
#include <ESP32Encoder.h>

#define NO_SWITCH_LR 0
#define SWITCH_LR 1
#define chanal_Swing_Left 1
#define chanal_Swing_Right 2
#define chanal_Gripper_Left 0
#define chanal_Gripper_Right 3
#define chanal_Stock_Tray_Left 4
#define chanal_Stock_Tray_Right 5
TaskHandle_t sonarTaskHandle = NULL;
TaskHandle_t switchGripperTaskHandle = NULL;
TwoWire Wire2 = TwoWire(1);
ESP32Encoder encoder;
Adafruit_PWMServoDriver servo_arm = Adafruit_PWMServoDriver(0x41, Wire2);

/* ค่าเซ็นเซอร์ตรวจจับเส้น */
//                   S0   S1   S2   S3
int sensor_min[] = { 100, 115, 140, 170 };  // ดำ
int sensor_max[] = { 480, 550, 821, 735 };  // ขาว

/* ความเร็วเดินหน้า หยิบป๋อง */
int speed_pick_can = 25;       // ความเร็วสูงสุด
int speed_pick_can_slow = 15;  // ความเร็วต่ำสุด

/* ความเร็วเดินหน้า วางป๋อง */
int speed_place_can = 30;       //20    // ความเร็วสูงสุด
int speed_place_can_slow = 15;  //10// ความเร็วต่ำสุด

/* ค่าระยะจอด */
float pick_can_floor = 9.0;       // หยิบป๋อง ที่พื้น (หากหยิบไม่ถึงให้ลด หากชนกระป๋องให้เพิ่ม)
float pick_can_distance = 5.1;    //4.65   // หยิบป๋อง หน้าแท่นหยิบ (หากหยิบไม่ถึงให้ลด หากชนกระป๋องให้เพิ่ม)
float place_can_distance = 2.25;  //2.55  // วางป๋อง หน้าแท่นวาง (หากวางเลยแท่นให้เพิ่ม หากวางไม่ถึงแท่นให้ลด)

/* ค่าระยะจอดหน้าแท่นวาง วางพร้อมกัน 2 ใบ */
int place_LR = 210;  // วางหลุมข้าง ซ้าย ขวา (หากถอยเลยหลุมให้ลด)

/* ค่าระยะจอดหน้าแท่นวาง วางที่ละข้าง */
int place_left_side = 100 + 125;   // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องซ้าย (หากถอยเลยหลุมให้ลด)
int place_left_center = 20 + 35;   // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องกลาง (หากถอยเลยหลุมให้ลด)
int place_right_center = 20 + 35;  // ค่าระยะจอดกรณีมือขวาวางกระป๋องกลาง (หากถอยเลยหลุมให้ลด)
int place_right_side = 100 + 125;  // ค่าระยะจอดกรณีมือขวาวางกระป๋องขวา (หากถอยเลยหลุมให้ลด)

/* ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้ ซ้าย ขวา สลับกัน */
int switch_moveToPickCan_distance = 410;        //550       // ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้บนแท่น (หากหยิบไม่ถึงให้เเพิ่ม หากชนกระป๋องให้ลด)
int switch_moveToPickCan_distance_floor = 410;  //550  // ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้ที่พื้น (หากหยิบไม่ถึงให้เเพิ่ม หากชนกระป๋องให้ลด)

/* ค่าระยะถอยออก ตอนหยิบและตอนวาง (400 = default) */
unsigned long after_pick_can_distance = 725;   // ระยะถอย หลังจากหยิบกระป๋อง (หากถอยเกิน 1 ช่องให้ลด หากถอยไม่ถึง 1 ช่องให้เพิ่ม)
unsigned long after_place_can_distance = 725;  // ระยะถอย หลังจากวางกระป๋อง (หากถอยเกิน 1 ช่องให้ลด หากถอยไม่ถึง 1 ช่องให้เพิ่ม)

float power_factor = 1.0;
int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
float current_degree = 0;
float previous_error_forward = 0;
byte servo_pin[] = { 6, 5, 4, 0, 1, 2, 3 };
bool sonar_enable = 0, mode_setCan_Stock = 0, mode_Can_Place_LR = 0;

long delayALL = 50;
/*--------------------------------------------------------------------------------------------------------*/
///////////////////// ASSEMBLYMODE /////////////////////
int Swing_Left = 60;   //S0 สวิงแขนซ้าย เพิ่มง้างออก ลด หุบเข้า
int Swing_Right = 55;  //S1 สวิงแขนขวา เพิ่มง้างออก ลด หุบเข้า
////////////////////////////////////////////////////////
int Open_Left = 73;        //S2 อ้ามือ ชุดมือจับมือซ้ายค่ามากยิ่งหุบ
int Close_Left = 73 + 55;  //S2 หุบมือ ชุดมือจับมือซ้ายค่าน้อยยิ่งอ้า
////////////////////////////////////////////////////////
int Open_Right = 79;        //S3 อ้ามือ ชุดมือจับมือขวา ค่ามากยิ่งหุบ
int Close_Right = 79 + 55;  //S3 หุบมือ ชุดมือจับมือขวา ค่าน้อยยิ่งอ้า
////////////////////////////////////////////////////////
int Tray_In_Left = 88;          // S4 เก็บถาดด้านซ้ายเข้า ค่ามากยิ่งเข้า 145 - 24
int Tray_Out_Left = 88 - 70;    // S4 เอาถาดด้านซ้ายออก ค่าน้อยยิ่งออก
int Tray_In_Right = 100;        // S5 เก็บถาดด้านขวาเข้า ค่าน้อยยิ่งเข้า
int Tray_Out_Right = 100 + 70;  // S5 เอาถาดด้านขวาออก ค่ามากยิ่งออก
////////////////////////////////////////////////////////
int Stock_Left = 60 + 94;   // S0 สวิงแขนเก็บกระป๋องซ้าย เพิ่มง้างออก ลด หุบเข้า
int Stock_Right = 55 + 95;  // S1 สวิงแขนเก็บกระป๋องขวา เพิ่มง้างออก ลด หุบเข้า
////////////////////////////////////////////////////////
//////////////// ASSEMBLYMODE SWITCH CAN ///////////////
int swing_switch_can_left = 26;   //S0 หุบแขนเข้าเพื่อสลับกระป๋อง แขนซ้าย ค่าน้อยยิ่งหุบเข้า
int swing_switch_can_right = 29;  //S1 หุบแขนเข้าเพื่อสลับกระป๋อง แขนขวา ค่าน้อยยิ่งหุบเข้า
////////////////////////////////////////////////////////
//////////////// ASSEMBLYMODE PLACE CAN ////////////////
int Swing_Left_side = 69;     //S0 สวิงแขนซ้าย วางป๋องซ้าย เพิ่มง้างออก ลด หุบเข้า
int Swing_Left_center = 30;   //S0 สวิงแขนซ้าย วางป๋องกลาง เพิ่มง้างออก ลด หุบเข้า
int Swing_Right_side = 70;    //S1 สวิงแขนขวา วางป๋องขวา เพิ่มง้างออก ลด หุบเข้า
int Swing_Right_center = 30;  //S1 สวิงแขนขวา วางป๋องกลาง เพิ่มง้างออก ลด หุบเข้า
////////////////////////////////////////////////////////
/////////////////////// Air Drop ///////////////////////
int Open_Drop_Left = 9;   //S2 มือซ้าย อ้ามือเล็กน้อยเพื่อวางป๋องให้ลงหลุม ค่ามากยิ่งอ้า
int Open_Drop_Right = 9;  //S3 มือขวา อ้ามือเล็กน้อยเพื่อวางป๋องให้ลงหลุม ค่ามากยิ่งอ้า
////////////////////////////////////////////////////////
int open_setCan = 9;  // คลายมือเล็กน้อยตอน setCan
////////////////////////////////////////////////////////
int swingL_IN = 13;         // S0 ค่าตั้งการ์ดแขนซ้าย
int swingR_IN = 13;         // S1 ค่าตั้งการ์ดแขนขวา
int lift_Sensitivity = 28;  // ตัวคูนลิฟท์
int switch_degree = 22;
int switch_flag = 0;
int stock_flag = 0;
int lift_target = 0;
int swing_current_degree[] = { 0, 0 };
char can_in_stock[2] = { 'u', 'u' };
int position_stan[4] = { 'u', 'u', 'u', 'u' };

int Open_Stock_Left = Open_Left - 45;      // S2 เปิดมือซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Open_Stock_Right = Open_Right - 45;    // S2 เปิดมือขวา (เพิ่มหุบเข้า ลดอ้าออก)
int Swing_Stock_Left = Swing_Left + 94;    // S0 สวิงแขนซ้าย เก็บวัตถุ (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Stock_Right = Swing_Right + 95;  // S1 สวิงแขนขวา เก็บวัตถุ (เพิ่มอ้าออก ลดหุบเข้า)

void setup() {
  Serial.begin(115200);
  initialize();
  xTaskCreatePinnedToCore(liftLoop, "liftLoop", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(sonarLoop, "sonarLoop", 2048, NULL, 1, &sonarTaskHandle, 0);
  xTaskCreatePinnedToCore(switchGripperLoop, "switchGripperLoop", 2048, NULL, 1, &switchGripperTaskHandle, 1);
  xTaskCreatePinnedToCore(stockLoop, "stockLoop", 2048, NULL, 1, NULL, 0);
  vTaskSuspend(sonarTaskHandle);
  vTaskSuspend(switchGripperTaskHandle);
  Wire2.begin(4, 13);
  // setupServo();
  servo_arm.begin();
  servo_arm.setOscillatorFrequency(27000000);
  servo_arm.setPWMFreq(50);
  // servoArmWrite(chanal_Gripper_Left, Close_Left + 2);
  // servoArmWrite(chanal_Gripper_Right, Close_Right + 2);
  // servoArmWrite(chanal_Swing_Left, Swing_Left_center - 3);
  // servoArmWrite(chanal_Swing_Right, Swing_Right_center - 1);
  // servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  // servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
  // lift(2);

  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);

  STOP();
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  STOP();

  lift(14);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
  delay(750);
  servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
  delay(500);
  lift(6);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Open_Stock_Left);
  delay(500);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  delay(500);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  delay(500);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  lift(3);

  STOP();

  lift(14);
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
  delay(750);
  servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
  delay(500);
  lift(6);
  delay(500);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  delay(500);
  lift(13);
  delay(750);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  lift(3);

  STOP();
  delay(250);
  ///////////////////////// เปิดอ่านค่า เซนเซอร์ ///////////////////////////
  // assemblyMode();        // ประกอบ และปรับค่า Servo (ตั้งค่าเริ่มต้น, โหมดสลับกระป๋อง, ตั้งเซอร์โวหาหลุม)  เลขโชว์ที่คอม
  // test_stock();          // ทดสอบสต็อกเข้า/ออก
  // ShowValue_Sensor();    // โชว์ค่าเซ็นเซอร์ตรวจจับเส้น เลขโชว์ที่หุ่นยนต์
  // ShowDistanceSensor();  // โชว์ค่าเซ็นเซอร์วัดระยะทาง  เลขโชว์ที่คอม
  // calibrateIMU();        // Calibrate เซ็นเซอร์ไจโร ไม่มีโชว์
  // ShowDistanceSensorLCD();
  ////////////////////////////////////////////////////////////////////////

  // Can1();
  // Can2();
  // Can3();
  // Can4();

  // measureRobot();         // ลิฟท์ขึ้น หุบมือ และกางแขนออกถึงถาด
  // retractArmIN_Setup();   // พับแขนเข้าตัว ลิฟท์ลง (ป้องกันการชนขอบสนาม)
}

void loop() {
  // KA();
  // STOP();
  // MoveBlock60(1);
  // spinDegree(90);

  // Can1();  // ออกจากจุดสตาร์ท ไปหยิบกระป๋อง และไปวางแท่นที่ 1
  // Can2();  // ไปหยิบกระป๋อง และไปวางแท่นที่ 2
  // Can3();  // ไปหยิบกระป๋อง และไปวางแท่นที่ 3

  // test_EndMission(); /* ทดสอบ EndMission(); หลังจากวางกระป๋องชุดที่ 3 เสร็จ หุ่นยนจ์วิ่งกลับจุดสตาร์ท */
}