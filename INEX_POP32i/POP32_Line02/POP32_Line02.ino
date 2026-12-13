#include <POP32.h>
#include "PID_POP32.h"
#define LEFT_SENSOR 0
#define RIGHT_SENSOR 7

void setup() {
  setSensorPins((const int[]){
                  0, 1, 2, 3, 4, 5, 6, 7 },
                8);  //ตั้งค่าเซ็นเซอร์จากซ้ายไปขวาและกำหนดจำนวนเซ็นเซอร์
  // setCalibrate(4000);  //คาริเบทค่าเซ็นเซอร์ค่าหาต่ำสุดและสูงสุด
  //setSensitive(20);                                   //ปรับให้เริ่มอ่านเส้นสีดำที่กี่ %

  setSensorMax((const int[]){ 3833, 3833, 3833, 3833, 3833, 3833, 3833, 3833 });  // ขาว
  setSensorMin((const int[]){ 552, 645, 603, 682, 534, 672, 690, 600 });

  waitSW_OK_bmp();  //รอจนกว่าจะกด SW_OK
  beep();
  delay(1000);  //หน่วงเวลา 1000 มิลลิ

  //คำสั่งวิ่งตามเส้นใช้ sensor จับแยก (sensor,ความเร็ว,KP,KI,KD)
  fjc(0, 50, 0.1, 0, 0.1);  // sensor 0 เจอเส้นแล้ว stop
  //วิ่งตามเส้นแบบจับเวลา (เส้นสีขาว(1)สีดำ(0)),(ความเร็ว),(รอบเวลา),(KP),(KD)
  // lineFollow_PID_with_time(0,50,4000,0.25,1);
  //showv();  // แสดง ค่า ใน array แบบ เรียก ฟังก์ชัน

  motor(1, 0);
  motor(2, 0);
}

void loop() {

  // lineFollow_PID_show(30, 0.1, 0, 0.1); // ดูค่า position(adc)  กับ Err
  // ใช้อ่านค่า sensors โดยใช้กับ 8 sensors แผง
  // oled.text(0, 0, "A0: %d   ", ADC_read(0));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A0
  // oled.text(2, 0, "A1: %d   ", ADC_read(1));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A1
  // oled.text(4, 0, "A2: %d   ", ADC_read(2));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A2
  // oled.text(6, 0, "A3: %d   ", ADC_read(3));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A3
  // oled.text(0, 10, "A4: %d  ", ADC_read(4));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A4
  // oled.text(2, 10, "A5: %d  ", ADC_read(5));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A5
  // oled.text(4, 10, "A6: %d  ", ADC_read(6));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A6
  // oled.text(6, 10, "A7: %d  ", ADC_read(7));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A7
  // oled.show();

  // oled.text(0, 0, "A0: %d   ", analog(A0));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A0
  // oled.text(2, 0, "A1: %d   ", analog(A1));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A1
  // oled.text(4, 0, "A2: %d   ", analog(A2));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A2
  // oled.text(6, 0, "A3: %d   ", analog(A3));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A3
  // oled.text(0, 10, "A4: %d  ", analog(A4));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A4
  // oled.text(2, 10, "A5: %d  ", analog(A5));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A5
  // oled.text(4, 10, "A6: %d  ", analog(A6));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A6
  // oled.text(6, 10, "A7: %d  ", analog(A7));  //คำสั่งอ่านค่าสัญญาณ analog จากเซ็นเซอร์ขา A7
  // oled.show();

  //  oled.text(0,0,"Adc: %d   ",readline());         //คำสั่งอ่านค่า readline ของเซ็นเซอร์จาก A0 ถึง A3
  //  oled.show();                                    //แสดงผลผ่านหน้าจอ

  //คำสั่งวิ่งตามเส้น(ความเร็ว,KP,KI,KD)
  // lineFollow_PID(30, 0.1, 0, 0.1);

  //(วิ่งตามเส้นแบบเร่งความเร็ว (เส้นสีขาว(1)สีดำ(0)),(ความเร็วเริ่มต้น),(ความเร็วสูงสุด),(รอบเวลา),(KP),(KD)
  // lineFollow_upSpeed_with_time(1,30,80,0.03,0.25,1);

  //วิ่งตามเส้นแบบจับเวลา (เส้นสีขาว(1)สีดำ(0)),(ความเร็ว),(รอบเวลา),(KP),(KD)
  // lineFollow_PID_with_time(1,40,400,0.25,1);

  //วิ่งตามเส้นเจอเส้นตัดแล้วหยุด (เส้นสีขาว(1)สีดำ(0)),(ความเร็ว),(ผลบวกของเซ็นเซอร์ตัวละ 100),(KP),(KD)
  // lineFollow_PID_until_frontSensor(1,40,400,0.25,1);

  // motor(1, 30);
  // motor(2, 30);
  // delay(1000);

  // motor(1, 30);
  // motor(2, -30);
  // delay(1000);

  // motor(1, 0);
  // motor(2, 0);
  // delay(1000);

  // motor(1, -30);
  // motor(2, 30);
  // delay(1000);
}
