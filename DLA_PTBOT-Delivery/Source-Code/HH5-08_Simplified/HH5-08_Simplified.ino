#include <PTBOTAtomVX.h>
#include <ESP32Encoder.h>

float power_factor = 1.0;
int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
float current_degree = 0;
float previous_error_forward = 0;
byte servo_pin[] = { 6, 5, 4, 0, 1, 2, 3 };
bool sonar_enable = 0, mode_setCan_Stock = 0, mode_Can_Place_LR = 0;
long delayALL = 75;
TaskHandle_t sonarTaskHandle = NULL;
TaskHandle_t switchGripperTaskHandle = NULL;
int lift_Sensitivity = 28;  // ตัวคูณลิฟต์
int switch_degree = 22;
int switch_flag = 0;
int stock_flag = 0;
int lift_target = 0;
int swing_current_degree[] = { 0, 0 };
char can_in_stock[2] = { 'u', 'u' };
int position_stan[4] = { 'u', 'u', 'u', 'u' };
TwoWire Wire2 = TwoWire(1);
ESP32Encoder encoder;
Adafruit_PWMServoDriver servo_arm = Adafruit_PWMServoDriver(0x41, Wire2);

#define chanal_Swing_Left 1
#define chanal_Swing_Right 2
#define chanal_Gripper_Left 0
#define chanal_Gripper_Right 3
#define chanal_Stock_Tray_Left 4
#define chanal_Stock_Tray_Right 5

//                   S0   S1   S2   S3
int sensor_min[] = { 100, 115, 100, 130 };  // ดำ
int sensor_max[] = { 680, 700, 700, 870 };  // ขาว

// เดินหน้าหยิบป๋อง
int speed_pick_can = 25;       // ความเร็วสูงสุด
int speed_pick_can_slow = 15;  // ความเร็วต่ำสุด

// เดินหน้าวางป๋อง
int speed_place_can = 30;       // ความเร็วสูงสุด
int speed_place_can_slow = 15;  // ความเร็วต่ำสุด

// ระยะจอด
float pick_can_floor = 0;        // หยิบที่พื้น (เดินไม่ถึงให้ลด เกินให้เพิ่ม)
float pick_can_distance = 5;     // หยิบที่แท่น (เดินไม่ถึงให้ลด เกินให้เพิ่ม)
float place_can_distance = 2.5;  // วางที่แท่น (เดินไม่ถึงให้ลด เกินให้เพิ่ม)
int place_LR = 200;              // วางที่แท่นพร้อมกัน (ถอยเกินให้ลด ถอยน้อยให้เพิ่ม)
int place_left_side = 175;       // วางที่แท่นที่ละข้าง (ถอยเกินให้ลด ถอยน้อยให้เพิ่ม)
int place_left_center = 80;      // วางที่แท่นที่ละข้าง (ถอยเกินให้ลด ถอยน้อยให้เพิ่ม)
int place_right_center = 80;     // วางที่แท่นที่ละข้าง (ถอยเกินให้ลด ถอยน้อยให้เพิ่ม)
int place_right_side = 175;      // วางที่แท่นที่ละข้าง (ถอยเกินให้ลด ถอยน้อยให้เพิ่ม)

// ระยะเดินหยิบป๋องที่สลับไว้ ซ้ายขวา สลับกัน (ไม่ถึงให้เพิ่ม เกินให้ลด)
int switch_moveToPickCan_distance = 410;
int switch_moveToPickCan_distance_floor = 410;

// ระยะถอยออก ตอนหยิบ ตอนวาง (ถอยเกินช่องให้ลด ถอยไม่ถึงช่องให้เพิ่ม)
unsigned long after_pick_can_distance = 700;
unsigned long after_place_can_distance = 725;

int Swing_Left = 60;                        // S0 สวิงแขนซ้าย (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Right = 55;                       // S1 สวิงแขนขวา (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Left_side = Swing_Left + 10;      // S0 สวิงแขนซ้าย วางวัตถุซ้าย (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Left_center = Swing_Left - 40;    // S0 สวิงแขนซ้าย วางวัตถุกลาง (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Right_side = Swing_Right + 10;    // S1 สวิงแขนขวา วางวัตถุขวา (เพิ่มอ้าออก ลดหุบเข้า)
int Swing_Right_center = Swing_Right - 40;  // S1 สวิงแขนขวา วางวัตถุกลาง (เพิ่มอ้าออก ลดหุบเข้า)
int Stock_Left = Swing_Left + 93;           // S0 สวิงแขนซ้าย เก็บวัตถุ (เพิ่มอ้าออก ลดหุบเข้า)
int Stock_Right = Swing_Right + 93;         // S1 สวิงแขนขวา เก็บวัตถุ (เพิ่มอ้าออก ลดหุบเข้า)
int swingL_IN = Swing_Left - 45;            // S0 แขนซ้าย ตั้งการ์ด
int swingR_IN = Swing_Right - 45;           // S1 แขนขวา ตั้งการ์ด
int swing_switch_can_left = 26;             // S0 สวิงแขนซ้าย สลับกระป๋อง (ลดหุบเข้า เพิ่มอ้าออก)
int swing_switch_can_right = 29;            // S1 สวิงแขนซ้าย สลับกระป๋อง (ลดหุบเข้า เพิ่มอ้าออก)

int Open_Left = 85;                     // S2 เปิดมือซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Open_Right = 90;                    // S3 เปิดมือขวา (เพิ่มหุบเข้า ลดอ้าออก)
int Close_Left = Open_Left + 45;        // S2 ปิดมือซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Close_Right = Open_Right + 45;      // S3 ปิดมือขวา (เพิ่มหุบเข้า ลดอ้าออก)
int Open_Drop_Left = Open_Left - 75;    // S2 อ้ามือซ้ายเล็กน้อย เพื่อวางวัตถุให้ลงหลุม (เพิ่มอ้าออก ลดหุบเข้า)
int Open_Drop_Right = Open_Right - 75;  // S3 อ้ามือขวาเล็กน้อย เพื่อวางวัตถุให้ลงหลุม (เพิ่มอ้าออก ลดหุบเข้า)

int Tray_In_Left = 95;                    // S4 เก็บถาดซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Tray_In_Right = 100;                  // S5 เก็บถาดขวา (ลดหุบเข้า เพิ่มอ้าออก)
int Tray_Out_Left = Tray_In_Left - 70;    // S4 อ้าถาดซ้าย (เพิ่มหุบเข้า ลดอ้าออก)
int Tray_Out_Right = Tray_In_Right + 70;  // S5 อ้าถาดขวา (ลดหุบเข้า เพิ่มอ้าออก)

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

  // test_stock();          // ทดสอบสต็อก
  // ShowValue_Sensor();    // เซ็นเซอร์จับเส้น โชว์ที่หุ่นยนต์
  // ShowDistanceSensor();  // เซ็นเซอร์ระยะทาง โชว์ที่คอม
  // calibrateIMU();        // เซ็นเซอร์ไจโร ไม่มีโชว์

  modesetCanStock(1);  // 0 = no setCan หลังหยิบป๋องออกจากถาดก่อนวางป๋องบนแท่น 15cm, 1 = run setCan หลังหยิบป๋องออกจากถาดก่อนวางป๋องบนแท่น 15cm
  modeCanPlaceLR(1);
}

void loop() {
  STOP();
  PickManual(0);
  // Operation();
  // Experiment();
}