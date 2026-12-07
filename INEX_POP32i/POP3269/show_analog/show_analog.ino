#include <POP32.h>  // เรียก library(โปรแกรมที่เขียนไว้) ของบอร์ด
//************** กำหนดตัวแปรแบบสาธารณะ *********************************
void setup() {
  // พื้นที่เขียนโปรแกรม
  oled.clear();              // เคลียหน้าจอ
  oled.text(0, 0, "SW_OK");  // ตำแหน่ง 0,0 แสดง "SW_OK"
  oled.show();               // สั่งอัปเดทหน้าจอ *ต้องมีคำสั่งนี้ถึงจะแสดง
  waitSW_OK();               // รอกดปุ่ม OK  เมื่อกดปุ่ม OK ก็จะทำงานบรรทัดต่อไป
  oled.clear();              // เคลียหน้าจอ
  show_analog(); // โชว์ค่า ออก OLED
}
void loop() {
  // * ปล่อยว่างไว้
}
void show_analog(){  // ฟังก์ซัน 
  while(1){
    oled.text(0, 0, "a1=%d    ",analog(1));  // %d แสดงค่า a1
    oled.text(2, 0, "a3=%d    ",analog(3));
    oled.text(4, 0, "a6=%d    ",analog(6));
    oled.text(6, 0, "a8=%d    ",analog(8));
    oled.show(); 
  }
}