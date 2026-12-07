#include <PTBOTAtomVX.h>
#include "src\Adafruit_TCS34725\Adafruit_TCS34725.h"
#include <Preferences.h>
// Define pins for Wire1 (ESP32 second I2C bus) Connect Sensor RGB
// ENC1> SDA1 = 14 | ENC2> SDA1 = 25 | ENC3> SDA1 = 36
// ENC1> SCL1 = 27 | ENC2> SCL1 = 26 | ENC3> SCL1 = 39
#define SDA1 25
#define SCL1 26
// Create an instance of the TCS34725 sensor
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_24MS, TCS34725_GAIN_1X);
Preferences preferences;  // ใช้บันทึกค่าคาลิเบรตเซนเซอร์เส้นลง Flash ไม่ต้องคาลิเบรตซ้ำทุกครั้งที่เปิดเครื่อง

extern int sensor_min[];
extern int sensor_max[];
extern int sensor_blue[];
extern int sensor_blue_tolerance;

float power_factor = 1.0;

int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
float current_degree = 0, current_degree_P = 0;
float previous_error_forward = 0;
bool state_Bridge = 0;

extern int ServoLock0;
extern int ServoDrop1;
extern int ServoDrop2;
extern int ServoLock1;
extern int ServoDrop3;
extern int ServoDrop4;
extern int ServoLock_Flag;
extern int sensorDifference_hole;
extern int speed;                     /* ความเร็วมอเตอร์ ปกติ (ความเร็วมอเตอร์ 0-100) */
extern int ExitStart;                 /* ระยะทางเดินออกจากจุดสตาร์ท 1 ช่อง (เวลา 1000 = 1วินาที) */
extern int WalkOneBlock;              /* ระยะทางเดิน 1 ช่อง (เวลา 1000 = 1วินาที) */
extern int speedBack;                 /* ความเร็วมอเตอร์ถอยหลังออกจากเส้นดำ (ความเร็วมอเตอร์ 0-100) */
extern int Backword_ExitLineBlack;    /* ระยะทาง ถอยออกจากเส้นดำก่อนเลี้ยว (เวลา 1000 = 1วินาที) */
extern int speedBack_Color;
extern int WalkOneBlock_ColorExit;    /* ระยะทางเดิน 1 ช่อง หลังจากหุ่นยนต์หมุน 180 องศา ออกจากพื้นที่วางลูกบาศก์ (เวลา 1000 = 1วินาที) */
extern int Distance_color;            /* ระยะทาง เข้าเช็คพื้นสีวางลูกบาศก์ (เวลา 1000 = 1วินาที) */
extern int timeCheckColor;            /* หน่วงเวลาเช็คพื้นสี เพื่อวางลูกบาศก์ */
extern int rgbSampleCount;            /* จำนวนรอบอ่าน RGB มาเฉลี่ย */
extern int rgbSampleDelay;            /* เวลาหน่วงระหว่างแต่ละรอบอ่าน RGB */
extern byte holeSampleCount;          /* จำนวนรอบอ่านเช็คหลุมดำ */
extern int holeSampleDelay;           /* เวลาหน่วงระหว่างแต่ละรอบเช็คหลุมดำ */
extern int colorCheckRetries;         /* จำนวนรอบที่ลองวัดสีซ้ำก่อนยอมแพ้ */
extern int STEP1_min_speed;           /* ความเร็วเริ่มต้น/ก่อนหยุด ตอนเดินตรงใน STEP1 */
extern float STEP1_kp;                /* KP คุมการเดินตรงใน STEP1 */
extern float STEP1_kd;                /* KD คุมการเดินตรงใน STEP1 */
extern int STEP1_ramp_up;             /* ระยะเวลาเร่งความเร็ว (ms) */
extern int STEP1_ramp_down;           /* ระยะเวลาลดความเร็วก่อนหยุด (ms) */
extern int Bridge_min_speed;           /* ความเร็วเริ่มต้น/ก่อนหยุด ตอนเดินตรงใน Bridge */
extern float Bridge_kp;                /* KP คุมการเดินตรงใน Bridge */
extern float Bridge_kd;                /* KD คุมการเดินตรงใน Bridge */
extern int Bridge_ramp_up;             /* ระยะเวลาเร่งความเร็ว (ms) */
extern int Bridge_ramp_down;           /* ระยะเวลาลดความเร็วก่อนหยุด (ms) */
extern unsigned long gyroSettleDelay; /* เวลารอให้ไจโรตกนิ่งก่อนตั้งศูนย์มุม */
extern float pitch_sensitivity;       /* ความไวเริ่มตรวจจับอุปสรรคจาก PITCH ที่เปลี่ยนจาก baseline (องศา) */
extern float pitch_threshold;         /* ค่าแบ่งประเภทหลังเดินยืนยัน: มากกว่า = สะพาน, ไม่เกิน = ตะเกียบ */
extern unsigned long makingSure;      /* เวลา(ms) เดินหน้ายืนยันต่อ หลังตรวจพบการเปลี่ยนแปลงของ PITCH ครั้งแรก */
extern int Speed_Chopsticks;          /* ความเร็วมอเตอร์ วิ่งบนตะเกียบ (ความเร็วมอเตอร์ 0-100) */
extern int Distance_ChopSticks;       /* ระยะทางเดินข้ามตะเกียบ (เวลา 1000 = 1วินาที) */
extern int Distance_ChopSticksBack;   /* ระยะทางเดินข้ามตะเกียบกลับคืน (เวลา 1000 = 1วินาที) */
extern int Backword_ExitBridge;       /* ระยะทางถอยออกจากบนขอบสะพาน */
extern int Speed_Bridge;              /* ความเร็วมอเตอร์ วิ่งบนสะพาน (ความเร็วมอเตอร์ 0-100) */
extern int Distance_Bridge_Up;        /* ระยะทางเดินขึ้นสะพาน (เวลา 1000 = 1วินาที) */
extern int Distance_Bridge_Down;      /* ระยะทางเดินลงสะพาน (เวลา 1000 = 1วินาที) */
extern int Distance_Bridge_Up_Back;   /* ระยะทางเดินขึ้นสะพาน (เวลา 1000 = 1วินาที) */
extern int BRIDGE_SIDE;               /* เซนเซอร์จับด้านข้างสะพาน เข้าใกล้ขอบข้างสะพาน */
extern int Backword_ExitSide;         /* ระยะทางถอยออกขอบข้างสะพาน */
extern int LineColor;
extern int LineMain;
extern int Backword_ExitBlackhole;
extern int Check_Blackhole;
extern int Distance_Check_ChopSticks;
extern float degree_ChS;
extern float degree_Br;
extern int Distance_color;
extern int Bridge_Mode;
//---------------------------------------
bool Mode = 0;
int Step = 0;
int C1;
int C2;
int C3;
int C4;
//---------------------
int CHeck_SetFront_L = 0;
int CHeck_SetFront_R = 0;
int SetFront_L = 30;
int SetFront_R = 8;
///////////////////////////////--ค่าปรับจูนทั้งหมดอยู่ใน Tuning.ino--//////////////////////////////////////////////////

void setup() {
  initialize();
  Serial.begin(115200);
  preferences.begin("config", false);
  initSensor();
  // loadCalibration();  // โหลดค่าคาลิเบรตเซนเซอร์เส้นล่าสุดที่เคยบันทึกไว้
  check_switch();

  //---------------ตั้งค่าความเร็วเลี้ยว และมุมองศาเลี้ยว Gyro Sensor---------------//
  setSpeed_spin(100);  // ความเร็วสูงสุด เลี้ยวแบบหมุน ปรับได้ตั้งแต่ 0-100
  //---------(เลขยิ่งน้อยมาก หุ่นยนต์ยิ่งเลี้ยวเกินมุมฉาก ปรับได้ตั้งแต่ 0.0-15.0)----------//
  setDegreeStop_SpinLeft(1.0);   // เลี้ยวแบบหมุน กำหนดความคลาดเคลื่อนที่ยอมรับได้ ซ้าย
  setDegreeStop_SpinRight(1.0);  // เลี้ยวแบบหมุน กำหนดความคลาดเคลื่อนที่ยอมรับได้ ขวา
  setDegreeStop_Spin180(1.0);    // เลี้ยวแบบหมุน กำหนดความคลาดเคลื่อนที่ยอมรับได้
  //-----------------------------------------------------------------------//
  STOP(); // ห้ามเอาออก
  setAngleOffset();
  current_degree = 0;
  current_degree_P = 0;

  //--------------------------

  // settingCube_RedBlue();      // ตั้งค่าเซอร์โวปล่อยลูกบาศก์ช่องที่ 1 และช่องที่ 3
  // settingCube_GreenYellow();  // ตั้งค่าเซอร์โวปล่อยลูกบาศก์ช่องที่ 2 และช่องที่ 4

  // ShowValue_Sensor_0_100();
  // ShowValue_Sensor_0_1000();  // เช็คค่าสีพื้นขาว-น้ำเงิน
  // calibrateMinMax();

  // ShowValue_RGB();          // เทสค่าสีพื้นที่วางลูกบาศก์ RGB
  // ShowValue_Gyro();           // เทสค่า Gyro
  // test_spin();                // จูนเลี้ยว 90 องศา และ 180 องศา

  // SetFront(30,230);
  // STEP1(WalkOneBlock);
  // SetFront_moveToGround(20);
  //---
  // FF(30, 400);       // เดินออกจากกรอบแดง START
  // STEP1(ExitStart);  // เดิน 1 ช่อง หลังจากกรอบแดง START
  //--------------------------------------------------------------------------------------//
  //--Start Mission--//
  // AutoStart();
  AutoStart2();
}

void loop() {
}
