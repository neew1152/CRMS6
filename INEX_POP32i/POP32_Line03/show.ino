void showv(){
  int numbers[] = {10, 20, 30, 40, 50}; // กำหนดค่าพร้อม
  int size = sizeof(setSensorMax) / sizeof(setSensorMax[0]); // หาจำนวนสมาชิก
  int roww=0; // แถวที่ 
  size=8;
  for (int i = 0; i < size; i++) {
    oled.text(roww,0,"Idex : %d  = %d ",i,_min_sensor_values[i]);  // ดูค่า index 
    oled.show();                                    //แสดงผลผ่านหน้าจอ
    roww=roww+1;
  }
  // Serial.println("--- อ่านค่าทั้งหมด ---");
  // for (int i = 0; i < size; i++) {
  //   Serial.print("Index ");
  //   Serial.print(i);
  //   Serial.print(": ");
  //   Serial.println(numbers[i]); // อ่านค่าที่ index i
  // }
}
void showv1(){
  int numbers[] = {10, 20, 30, 40, 50}; // กำหนดค่าพร้อม
  int size = sizeof(numbers) / sizeof(numbers[0]); // หาจำนวนสมาชิก
  int roww=0; // แถวที่ 
  for (int i = 0; i < size; i++) {
    oled.text(roww,0,"Idex : %d  = %d ",i,numbers[i]);  // ดูค่า index 
    oled.show();                                    //แสดงผลผ่านหน้าจอ
    roww=roww+1;
  }
  // Serial.println("--- อ่านค่าทั้งหมด ---");
  // for (int i = 0; i < size; i++) {
  //   Serial.print("Index ");
  //   Serial.print(i);
  //   Serial.print(": ");
  //   Serial.println(numbers[i]); // อ่านค่าที่ index i
  // }
}


void lineFollow_PID_show(int RUN_PID_speed , float RUN_PID_KP, float RUN_PID_KI, float RUN_PID_KD) {

  int speed_PID = RUN_PID_speed;
  int present_position = readline();   // อ่านมาได้ ถ้าซ้ายสุด = 0   ขวาสุด = 700 
  int setpoint = ((_NumofSensor - 1) * 100) / 2;  // จะเห็นค่ากลาง 350 
  errors = present_position - setpoint;
  if (errors == 0) integral = 0;
  integral = integral + errors ;
  derivative = (errors - previous_error) ;
  output = RUN_PID_KP * errors  + RUN_PID_KI * integral + RUN_PID_KD * derivative;
  int motorL = constrain(RUN_PID_speed + output, -100, 100);
  int motorR = constrain(RUN_PID_speed - output, -100, 100);
  //int motorL = constrain(RUN_PID_speed + output, -RUN_PID_speed, RUN_PID_speed);
  //int motorR = constrain(RUN_PID_speed - output, -RUN_PID_speed, RUN_PID_speed);
  // motor(1,motorL);
  // motor(2,motorR);
  previous_error = errors;
   oled.text(0,0,"Adc : %d   ",readline());         //คำสั่งอ่านค่า readline ของเซ็นเซอร์จาก A0 ถึง A3
   oled.text(2,0,"setp: %d   ",setpoint);         //ดูค่า setpoint
   oled.text(4,0,"err : %d   ",readline()-setpoint);  // ดูค่า err 
   oled.show();                                    //แสดงผลผ่านหน้าจอ
}