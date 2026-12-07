#include <PTBOTAtomVX.h>
#include <ESP32Encoder.h>

#define NO_SWITCH_LR 0
#define SWITCH_LR 1

/* ค่าเซ็นเซอร์ตรวจจับเส้น */
//                   S0   S1   S2   S3
int sensor_min[] = { 100, 115, 100, 130 };  // ค่าสีดำ
int sensor_max[] = { 680, 700, 700, 870 };  // ค่าสีขาว

/* ความเร็วเดินหน้า หยิบป๋อง */
int speed_pick_can = 25;       // ความเร็วสูงสุด
int speed_pick_can_slow = 15;  // ความเร็วต่ำสุด

/* ความเร็วเดินหน้า วางป๋อง */
int speed_place_can = 30;       //20    // ความเร็วสูงสุด
int speed_place_can_slow = 15;  //10// ความเร็วต่ำสุด

/* ค่าระยะจอด */
float pick_can_floor = 0;        // หยิบป๋อง ที่พื้น (หากหยิบไม่ถึงให้ลด หากชนกระป๋องให้เพิ่ม)
float pick_can_distance = 5;     //4.65   // หยิบป๋อง หน้าแท่นหยิบ (หากหยิบไม่ถึงให้ลด หากชนกระป๋องให้เพิ่ม)
float place_can_distance = 2.5;  //2.55  // วางป๋อง หน้าแท่นวาง (หากวางเลยแท่นให้เพิ่ม หากวางไม่ถึงแท่นให้ลด)

/* ค่าระยะจอดหน้าแท่นวาง วางพร้อมกัน 2 ใบ */
int place_LR = 200;  // วางหลุมข้าง ซ้าย ขวา (หากถอยเลยหลุมให้ลด)

/* ค่าระยะจอดหน้าแท่นวาง วางที่ละข้าง */
int place_left_side = 100 + 75;    // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องซ้าย (หากถอยเลยหลุมให้ลด)
int place_left_center = 20 + 60;   // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องกลาง (หากถอยเลยหลุมให้ลด)
int place_right_center = 20 + 60;  // ค่าระยะจอดกรณีมือขวาวางกระป๋องกลาง (หากถอยเลยหลุมให้ลด)
int place_right_side = 100 + 75;   // ค่าระยะจอดกรณีมือขวาวางกระป๋องขวา (หากถอยเลยหลุมให้ลด)

/* ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้ ซ้าย ขวา สลับกัน */
int switch_moveToPickCan_distance = 410;        //550       // ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้บนแท่น (หากหยิบไม่ถึงให้เเพิ่ม หากชนกระป๋องให้ลด)
int switch_moveToPickCan_distance_floor = 410;  //550  // ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้ที่พื้น (หากหยิบไม่ถึงให้เเพิ่ม หากชนกระป๋องให้ลด)

/* ค่าระยะถอยออก ตอนหยิบและตอนวาง (400 = default) */
unsigned long after_pick_can_distance = 700;   // ระยะถอย หลังจากหยิบกระป๋อง (หากถอยเกิน 1 ช่องให้ลด หากถอยไม่ถึง 1 ช่องให้เพิ่ม)
unsigned long after_place_can_distance = 725;  // ระยะถอย หลังจากวางกระป๋อง (หากถอยเกิน 1 ช่องให้ลด หากถอยไม่ถึง 1 ช่องให้เพิ่ม)

float power_factor = 1.0;
int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
float current_degree = 0;
float previous_error_forward = 0;
byte servo_pin[] = { 6, 5, 4, 0, 1, 2, 3 };
bool sonar_enable = 0, mode_setCan_Stock = 0, mode_Can_Place_LR = 0;

long delayALL = 75;

TaskHandle_t sonarTaskHandle = NULL;
TaskHandle_t switchGripperTaskHandle = NULL;
TwoWire Wire2 = TwoWire(1);

/*--------------------------------------------------------------------------------------------------------*/

#define chanal_Swing_Left 1
#define chanal_Swing_Right 2
#define chanal_Gripper_Left 0
#define chanal_Gripper_Right 3
#define chanal_Stock_Tray_Left 4
#define chanal_Stock_Tray_Right 5

///////////////////// ASSEMBLYMODE /////////////////////
int Swing_Left = 60;   //S0 สวิงแขนซ้าย เพิ่มง้างออก ลด หุบเข้า
int Swing_Right = 55;  //S1 สวิงแขนขวา เพิ่มง้างออก ลด หุบเข้า
////////////////////////////////////////////////////////
int Open_Left = 85;               //S2 อ้ามือ ชุดมือจับมือซ้ายค่ามากยิ่งหุบ
int Close_Left = Open_Left + 45;  //S2 หุบมือ ชุดมือจับมือซ้ายค่าน้อยยิ่งอ้า
////////////////////////////////////////////////////////
int Open_Right = 90;                //S3 อ้ามือ ชุดมือจับมือขวา ค่ามากยิ่งหุบ
int Close_Right = Open_Right + 45;  //S3 หุบมือ ชุดมือจับมือขวา ค่าน้อยยิ่งอ้า
////////////////////////////////////////////////////////
int Tray_In_Left = 95;                    // S4 เก็บถาดด้านซ้ายเข้า ค่ามากยิ่งเข้า
int Tray_Out_Left = Tray_In_Left - 70;    // S4 เอาถาดด้านซ้ายออก ค่าน้อยยิ่งออก
int Tray_In_Right = 100;                  // S5 เก็บถาดด้านขวาเข้า ค่าน้อยยิ่งเข้า
int Tray_Out_Right = Tray_In_Right + 70;  // S5 เอาถาดด้านขวาออก ค่ามากยิ่งออก
////////////////////////////////////////////////////////
int Stock_Left = Swing_Left + 93;    // S0 สวิงแขนเก็บกระป๋องซ้าย เพิ่มง้างออก ลด หุบเข้า
int Stock_Right = Swing_Right + 93;  // S1 สวิงแขนเก็บกระป๋องขวา เพิ่มง้างออก ลด หุบเข้า
////////////////////////////////////////////////////////
//////////////// ASSEMBLYMODE123 SWITCH CAN ///////////////
int swing_switch_can_left = 26;   //S0 หุบแขนเข้าเพื่อสลับกระป๋อง แขนซ้าย ค่าน้อยยิ่งหุบเข้า
int swing_switch_can_right = 29;  //S1 หุบแขนเข้าเพื่อสลับกระป๋อง แขนขวา ค่าน้อยยิ่งหุบเข้า
////////////////////////////////////////////////////////
//////////////// ASSEMBLYMODE PLACE CAN ////////////////
int Swing_Left_side = 69;                   //S0 สวิงแขนซ้าย วางป๋องซ้าย เพิ่มง้างออก ลด หุบเข้า
int Swing_Left_center = Swing_Left - 40;    //S0 สวิงแขนซ้าย วางป๋องกลาง เพิ่มง้างออก ลด หุบเข้า
int Swing_Right_side = 70;                  //S1 สวิงแขนขวา วางป๋องขวา เพิ่มง้างออก ลด หุบเข้า
int Swing_Right_center = Swing_Right - 40;  //S1 สวิงแขนขวา วางป๋องกลาง เพิ่มง้างออก ลด หุบเข้า
////////////////////////////////////////////////////////
/////////////////////// Air Drop ///////////////////////
int Open_Drop_Left = 10 + 5;   //S2 มือซ้าย อ้ามือเล็กน้อยเพื่อวางป๋องให้ลงหลุม ค่ามากยิ่งอ้า
int Open_Drop_Right = 10 + 5;  //S3 มือขวา อ้ามือเล็กน้อยเพื่อวางป๋องให้ลงหลุม ค่ามากยิ่งอ้า
////////////////////////////////////////////////////////

int open_setCan = 9;  // คลายมือเล็กน้อยตอน setCan
////////////////////////////////////////////////////////

int swingL_IN = 13;  // S0 ค่าตั้งการ์ดแขนซ้าย
int swingR_IN = 13;  // S1 ค่าตั้งการ์ดแขนขวา

int lift_Sensitivity = 28;  // ตัวคูนลิฟท์

int switch_degree = 22;
int switch_flag = 0;
int stock_flag = 0;
int lift_target = 0;
int swing_current_degree[] = { 0, 0 };
char can_in_stock[2] = { 'u', 'u' };
int position_stan[4] = { 'u', 'u', 'u', 'u' };

ESP32Encoder encoder;
Adafruit_PWMServoDriver servo_arm = Adafruit_PWMServoDriver(0x41, Wire2);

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
  // Setup Servo
  servo_arm.begin();
  servo_arm.setOscillatorFrequency(27000000);
  servo_arm.setPWMFreq(50);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);

  ///////////////////////// เปิดอ่านค่า เซนเซอร์ ///////////////////////////
  // test_stock();          // ทดสอบสต็อกเข้า/ออก
  // ShowValue_Sensor();    // โชว์ค่าเซ็นเซอร์ตรวจจับเส้น เลขโชว์ที่หุ่นยนต์
  // ShowDistanceSensor();  // โชว์ค่าเซ็นเซอร์วัดระยะทาง  เลขโชว์ที่คอม
  // calibrateIMU();        // Calibrate เซ็นเซอร์ไจโร ไม่มีโชว์
  ////////////////////////////////////////////////////////////////////////

  modesetCanStock(1);  // 0 = no setCan หลังหยิบป๋องออกจากถาดก่อนวางป๋องบนแท่น 15cm, 1 = run setCan หลังหยิบป๋องออกจากถาดก่อนวางป๋องบนแท่น 15cm
  modeCanPlaceLR(1);
}

void loop() {
  STOP();
  // Can1();
  Can2();
}