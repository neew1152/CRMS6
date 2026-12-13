// *** สร้างฟังก์ชันไว้ทำภารกิจเอง
void tr8(int speed, int senN) {  // เลี้ยวขวา ใช้ speed, sensor  จับเส้น
  int adf;//*ออกแบบเหมือน fjc // adf อ่าน ค่ากลาง sensor  ตัวที่ senN
  adf = (_min_sensor_values[senN] + _max_sensor_values[senN]) / 2;
  while (ADC_read(senN) < adf) {  // ADC_read(7)< adf  sensor(7) เจอ ขาว
    tr(speed); //เลี้ยวขวา
  }
  motor(1, 0);
  motor(2, 0);
}
void ssl(int speed, int senN) {  // หมุนซ้าย ใช้ speed, sensor  จับเส้น
  int adf;//*ออกแบบเหมือน fjc // adf อ่าน ค่ากลาง sensor  ตัวที่ senN
  adf = (_min_sensor_values[senN] + _max_sensor_values[senN]) / 2;
  while (ADC_read(senN) > adf) {  // ADC_read(0)>2000  sensor(0) เจอ ดำ
    sl(speed); //หมุนซ้าย
  }
  motor(1, 0);
  motor(2, 0);
}
void ssr(int speed, int senN) {  // หมุนขวา ใช้ speed, sensor  จับเส้น
  int adf;//*ออกแบบเหมือน fjc // adf อ่าน ค่ากลาง sensor  ตัวที่ senN
  adf = (_min_sensor_values[senN] + _max_sensor_values[senN]) / 2;
  while (ADC_read(senN) > adf) {  // ADC_read(0)>2000  sensor(0) เจอ ดำ
    sr(speed); //หมุนขวา
  }
  motor(1, 0);
  motor(2, 0);
}
void start1(int speed, int n) {  // ออกจุด start speed=เร็ว n=ระยะทาง
  motor(1, speed);
  motor(2, speed);
  delay(n);  // ออกจุด start n=ระยะทาง
}
void fjc(int senN, int RUN_PID_speed, float RUN_PID_KP, float RUN_PID_KI, float RUN_PID_KD) {
  // คำสั่งวิ่งตามเส้นใช้ sensor จับแยก (sensor,ความเร็ว,KP,KI,KD)
  int adf;  // adf อ่าน ค่ากลาง sensor  ตัวที่ senN
  // int adf_Min;
  // int adf_Max;
  // adf_Min = _min_sensor_values[senN];
  // adf_Max = _max_sensor_values[senN];
  // adf = (adf_Min + adf_Max) / 2;
  adf = (_min_sensor_values[senN] + _max_sensor_values[senN]) / 2;
  oled.text(0, 0, "adf_Min : %d   ", _min_sensor_values[senN]);
  oled.text(2, 0, "adf_Max : %d   ", _max_sensor_values[senN]);
  oled.text(4, 0, "adf     : %d   ", adf);
  oled.show();
  while (ADC_read(senN) > adf) {  // ADC_read(0)>2000  sensor(0) เจอ ดำ
    //คำสั่งวิ่งตามเส้น(ความเร็ว,KP,KI,KD)
    lineFollow_PID(RUN_PID_speed, RUN_PID_KP, RUN_PID_KI, RUN_PID_KD);
  }
  motor(1, 0);
  motor(2, 0);
}
void fdjc(int senN, int speed) {  // คำสั่งวิ่งตามเส้นใช้ sensor จับ , speed 
  int adf;  // adf อ่าน ค่ากลาง sensor  ตัวที่ senN
  adf = (_min_sensor_values[senN] + _max_sensor_values[senN]) / 2;
  oled.text(0, 0, "adf_Min : %d   ", _min_sensor_values[senN]);
  oled.text(2, 0, "adf_Max : %d   ", _max_sensor_values[senN]);
  oled.text(4, 0, "adf     : %d   ", adf);
  oled.show();
  while (ADC_read(senN) > adf) {  // ADC_read(0)>2000  sensor(0) เจอ ดำ
    fd(speed);
  }
  motor(1, 0);
  motor(2, 0);
}