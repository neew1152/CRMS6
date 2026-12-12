#include <PTBOTAtomVX.h>
#include <ESP32Encoder.h>
#include <SoftI2C.h>

#define NO_SWITCH_LR 0
#define SWITCH_LR 1

/* ค่าเซ็นเซอร์ตรวจจับเส้น */
//                   S0   S1   S2   S3
int sensor_min[] = { 140, 145, 155, 185 };  // ค่าสีดำ
int sensor_max[] = { 715, 775, 805, 850 };  // ค่าสีขาว

/* ค่าเซ็นเซอร์อ่านค่าสี */
int clear_color_left = 3000;   // ค่าสีเหลืองมือจับด้านซ้าย
int clear_color_right = 3000;  // ค่าสีเหลืองมือจับด้านขวา



/* ระยะทางเดินเข้าไปหยิบป๋องที่สลับไว้ แดงซ้าย เขียวขวา */
int switch_moveToPickCan_distance = 800;  // ค่าระยะจอดสลับป๋อง แดงซ้าย เขียวขวา เดินเข้าไปหยิบป๋องหน้าแท่นหยิบ

int switch_moveToPickCan_distance_floor = 800;  // ค่าระยะจอดสลับป๋อง แดงซ้าย เขียวขวา เดินเข้าไปหยิบป๋องที่พื้น

/* ค่าระยะจอดหน้าแท่นวาง */
int place_left_side = 250;     // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องซ้าย
int place_left_center = 150;   // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องกลาง
int place_right_side = 250;    // ค่าระยะจอดกรณีมือขวาวางกระป๋องขวา
int place_right_center = 150;  // ค่าระยะจอดกรณีมือขวาวางกระป๋องกลาง

float power_factor = 1.0;
int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
float current_degree = 0;
float previous_error_forward = 0;
byte servo_pin[] = { 6, 5, 4, 0, 1, 2, 3 };
bool sonar_enable = 0, mode_setCan_Stock = 0;

long delayALL = 100;

TaskHandle_t sonarTaskHandle = NULL;
TaskHandle_t switchGripperTaskHandle = NULL;
TwoWire Wire2 = TwoWire(1);
char Can_Station[2] = { 'g', 'r' };
int Station = 0;

int BackwardDlay = 525;       // ระยะถอยออกมาหลังจากจับกระป๋องเสร็จ
int BackwardDlayPlace = 350;  // ระยะถอยออกมาหลังจากวางกระป๋องเสร็จ

float place_can_distance = 7.5;  // ระยะจอดหน้าแท่นวาง
float pick_can_distance = 8.0;   // ระยะจอดหน้าแท่นจับ
float pick_can_floor = 13.5;     // ระยะจอดหน้าแท่นจับที่พื้น

void setup() {
  Serial.begin(115200);
  initialize();
  xTaskCreatePinnedToCore(liftLoop, "liftLoop", 2048, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(sonarLoop, "sonarLoop", 2048, NULL, 1, &sonarTaskHandle, 0);
  xTaskCreatePinnedToCore(switchGripperLoop, "switchGripperLoop", 2048, NULL, 1, &switchGripperTaskHandle, 1);
  xTaskCreatePinnedToCore(stockLoop, "stockLoop", 2048, NULL, 1, NULL, 0);
  vTaskSuspend(sonarTaskHandle);
  vTaskSuspend(switchGripperTaskHandle);
  // setupColorSensor();
  setupSensor();
  setupServo();
  lift(0);
  STOP();

  // /////////////////////>> วิธีการ Test <</////////////////////

  // 1 วัดค่าแสง Set ค่าแสง
  // ShowValue_Sensor();

  // 2 Set ค่าแขน
  //  ให้ Set ในแท็ป arm ตรง ///////////////////// 1 ASSEMBLYMODE /////////////////////

  // 3 ลอง Test lift 5 / 10 / 15
  // lift(5);

  // 4 Set Tune F / B
  // SetFront(20, 300);       // Tune หน้า กำหนด ความเร็ว,ระยะถอย
  // SetFront(20, 300, 'L');  // Tune หน้า กำหนด ความเร็ว,ระยะถอย,เลี้ยว
  // SetBack(20, 250);        // Tune หลัง กำหนด ความเร็ว,ระยะเดินหน้า
  // SetBack(20, 250, 'L');   // Tune หลัง กำหนด ความเร็ว,ระยะเดินหน้า,เลี้ยว

  // 5 Set FF / BB 1Box
  // FF(40, 700);       //  เดินหน้า ความเร็ว,ระยะเวลาเดิน
  // FF(40, 700, 'L');  //  เดินหน้า ความเร็ว,ระยะเวลาเดิน,เลี้ยว
  // BB(40, 700);       //  ถอยหลัง ความเร็ว,ระยะเวลาเดิน
  // BB(40, 700);       //  ถอยหลัง ความเร็ว,ระยะเวลาเดิน,เลี้ยว

  // 6 Test PickCan(5); หยิบกระป๋องจากแท่น 0 / 5 / 10 /  15
  // moveToCan(pick_can_distance);  //  Test ระยะหยุดหน้าแท่นจับบน
  // moveToCan(pick_can_floor);  //  Test ระยะหยุดหน้าแท่นจับบน
  // PickCan(5);  //  ความสูง 5 cm **
  // ถ้าต้องการหยุดเช็คหยุดหน้าแท่นแล้วกระป๋องไปเปิด STOP(); ในฟังชันPickCan

  // 7 Test placeCanOne/placeCanTwo โดยการจับวาง 4 Box
  // placeCanOne(5, 'l', 's');  // วางกระป๋อง ระยะแท่น5/10/15 แขน 'l'/'r' ตำแหน่งวาง  'l'/'c'/'r'/'s'
  // placeCanTwo(5, 'l', 's');  // วางกระป๋อง ระยะแท่น5/10/15 ตำแหน่งวางแขนซ้าย  'l'/'c'/'r'/'s' ตำแหน่งวางแขนขวา  'l'/'c'/'r'/'s'

  // 8 Test OnStockIN เก็บกระป๋องเข้าStock โดยใช้เป็น 'l' (ทางซ้าย) / 'r' (ทางขวา) / 'a' (ทั้งคู่)
  // OnStockIN('l');  //  เก็บกระป๋องเข้าStockทางซ้าย
  // OnStockIN('r');  //  เก็บกระป๋องเข้าStockทางขวา
  // OnStockIN('a');  //  เก็บกระป๋องเข้าStockทั้งคู่

  // 9 Test OnStockOut เก็บกระป๋องออกStock โดยใช้เป็น 'l' (ทางซ้าย) / 'r' (ทางขวา) / 'a' (ทั้งคู่)
  // OnStockOut('l');  // เอากระป๋องทางซ้ายออก
  // OnStockOut('r');  // เอากระป๋องทางขวาออก
  // OnStockOut('a');  // เอากระป๋องทางทั้งคู่ออก

  // Test CanTest ใช้สำหรับTest แท่น1 g|r วาง g แท่น2 y|y วาง2 y|y วาง r แท่น3 g|r วาง r วาง g
  // ให้ไปปิด STOP(); ในฟังชันPickCan
  // CanTest();
  ///////////////////////// เปิดอ่านค่า เซนเซอร์ ///////////////////////////
  // assemblyMode();            // ประกอบ และปรับค่า Servo (ตั้งค่าเริ่มต้น, โหมดสลับกระป๋อง, ตั้งเซอร์โวหาหลุม)
  // assemblyMode_switchCan();  // ปรับค่า Servo โหมดสลับกระป๋อง
  // assemblyMode_placeCan();   // ปรับค่า Servo ตั้งเซอร์โวหาหลุม
  // ShowValue_Sensor();        // โชว์ค่าเซ็นเซอร์ตรวจจับเส้น
  ShowDistanceSensor();      // โชว์ค่าเซ็นเซอร์วัดระยะทาง
  // calibrateCanColor();       // Calibrate เซ็นเซอร์อ่านค่าสีกระป่อง
  // calibrateIMU();            // Calibrate เซ็นเซอร์ไจโร
  ////////////////////////////////////////////////////////////////////////
  // modesetCanStock(1);  // 0 = no setCan หลังหยิบป๋องออกจากถาดก่อนวางป๋องบนแท่น 15cm, 1 = run setCan หลังหยิบป๋องออกจากถาดก่อนวางป๋องบนแท่น 15cm
  // measureRobot();      // หุบมือ และกางแขนออกถึงถาด
}

void loop() {
  // STOP();
  // retractArmIN_Setup();  // พับแขนเข้าตัว (ป้องกันการชนขอบสนาม)

  // Can1();  // ออกจากจุดสตาร์ท ไปหยิบกระป๋อง และไปวางแท่นที่ 1
  // Can2();  // ไปหยิบกระป๋อง และไปวางแท่นที่ 2
  // Can3();  // ไปหยิบกระป๋อง และไปวางแท่นที่ 3

  // ถ้ากรณีมีป๋องในถาด ให้ไปเขียนใน Can4 วางป๋องแท่นที่ 1 หรือแท่นที่ 2 ก็ได้ พร้อมเขียนกลับจุดจบ
  // แต่ถ้ากรณีไม่มีป๋องในถาด ให้ไปเขียนใน EndMission กลับจุดจบได้เลย
}