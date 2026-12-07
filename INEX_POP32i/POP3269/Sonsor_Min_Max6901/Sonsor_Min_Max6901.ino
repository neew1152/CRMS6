#include <POP32.h>


#define NUM_SENSOR 9 // จำนวน sensor A0 - A8
// #define CAL_TIME 5000  // เวลาคาลิเบรต (ms) * ใช้ ส่งค่า ที่  calibrateSensor(5000); ดีกว่า


uint16_t sensorMin[NUM_SENSOR]; //ตัวแปร ค่าตำสุด (สีดำ)
uint16_t sensorMax[NUM_SENSOR]; //ตัวแปร ค่าสูงสุด (สีขาว)
uint16_t sensorRef[NUM_SENSOR]; //ตัวแปร ค่ากลาง (Ref)


uint8_t sensorPin[NUM_SENSOR] = {   // ชื่อ analog A0 - A7 ผูกหมายเลขเซนเซอร์กับขา ADC
  A0, A1, A2, A3, A4, A5, A6, A7, A8
};


void setup() {
  beep();
  oled.clear();
  oled.text(0, 0, "     Line Sensor Calib");
  oled.text(2, 0, "    Press OK to start");
  oled.show();


  waitSW_OK_bmp();  // รอกดปุ่ม OK
  beep();

  // showSensorADC(); // แสดงค่า sensor 1 - 8
  calibrateSensor(5000); // อ่านค่า สูง - ต่ำ - กลาง Ref มาแสดง ใช้เวลา 5 วิ
}


void loop() {
 
}
void showSensorADC() {
  oled.clear();
  while(1) {
    // oled.text(0 , 0, "0 :%d    ", int(analog(sensorPin[0])));
    oled.text(0 , 0, "1 :%d    ", int(analog(sensorPin[1])));
    oled.text(1 , 0, "2 :%d    ", int(analog(sensorPin[2])));
    oled.text(2 , 0, "3 :%d    ", int(analog(sensorPin[3])));
    oled.text(3 , 0, "4 :%d    ", int(analog(sensorPin[4])));
    oled.text(4 , 0, "5 :%d    ", int(analog(sensorPin[5])));
    oled.text(5 , 0, "6 :%d    ", int(analog(sensorPin[6])));
    oled.text(6 , 0, "7 :%d    ", int(analog(sensorPin[7])));
    oled.text(7 , 0, "8 :%d    ", int(analog(sensorPin[8])));
    oled.show();
  }
 
}
void calibrateSensor(int CAL_TIME ) {
  // ตั้งค่าเริ่มต้น
  for (int i = 0; i < NUM_SENSOR; i++) {
    sensorMin[i] = 4095;  // Pop32 = 4095(12bit) ATX2 = 1024(8bit)
    sensorMax[i] = 0;
  }


  oled.clear();
  oled.text(0, 0, "Calibrating...");
  oled.text(2, 0, "Move over line");
  oled.show();


  uint32_t startTime = millis();


  while (millis() - startTime < CAL_TIME) {
    for (int i = 0; i < NUM_SENSOR; i++) {
      uint16_t val = analog(sensorPin[i]);


      if (val < sensorMin[i]) sensorMin[i] = val;
      if (val > sensorMax[i]) sensorMax[i] = val;
    }
  }


  // คำนวณค่า REF
  for (int i = 0; i < NUM_SENSOR; i++) {
    sensorRef[i] = (sensorMin[i] + sensorMax[i]) / 2;
  }


  beep();
  showCalibResult();
}


void showCalibResult() {
   // หน้า Min  *** จอแสดงได้ 8 แถว 20 คอลัม
  oled.clear();
  // oled.text(0 , 0, " 1:%d    ", int(sensorMin[0]));
  oled.text(0 , 0, " 1:%d    ", int(sensorMin[1]));
  oled.text(1 , 0, " 2:%d    ", int(sensorMin[2]));
  oled.text(2 , 0, " 3:%d    ", int(sensorMin[3]));
  oled.text(3 , 0, " 4:%d    ", int(sensorMin[4]));
  oled.text(4 , 0, " 5:%d    ", int(sensorMin[5]));
  oled.text(5 , 0, " 6:%d    ", int(sensorMin[6]));
  oled.text(6 , 0, " 7:%d    ", int(sensorMin[7]));
  oled.text(7 , 0, " 8:%d    ", int(sensorMin[8]));
  oled.show();
 
  // หน้า Max
  oled.text(0 , 9, "%d    ", int(sensorMax[1]));
  oled.text(1 , 9, "%d    ", int(sensorMax[2]));
  oled.text(2 , 9, "%d    ", int(sensorMax[3]));
  oled.text(3 , 9, "%d    ", int(sensorMax[4]));
  oled.text(4 , 9, "%d    ", int(sensorMax[5]));
  oled.text(5 , 9, "%d    ", int(sensorMax[6]));
  oled.text(6 , 9, "%d    ", int(sensorMax[7]));
  oled.text(7 , 9, "%d    ", int(sensorMax[8]));
  oled.show();
 
  // หน้า Ref
  oled.text(0 , 16, "%d  ", int(sensorRef[1]));
  oled.text(1 , 16, "%d  ", int(sensorRef[2]));
  oled.text(2 , 16, "%d  ", int(sensorRef[3]));
  oled.text(3 , 16, "%d  ", int(sensorRef[4]));
  oled.text(4 , 16, "%d  ", int(sensorRef[5]));
  oled.text(5 , 16, "%d  ", int(sensorRef[6]));
  oled.text(6 , 16, "%d  ", int(sensorRef[7]));
  oled.text(7 , 16, "%d  ", int(sensorRef[8]));
  oled.show();
}
