void fjc(int senN ,int RUN_PID_speed , float RUN_PID_KP, float RUN_PID_KI, float RUN_PID_KD){
  // คำสั่งวิ่งตามเส้นใช้ sensor จับแยก (sensor,ความเร็ว,KP,KI,KD)
  int adf;
  int adf_Min;
  int adf_Max;
  // adf อ่าน ค่ากลาง sensor  ตัวที่ senN
  adf_Min=_min_sensor_values[senN];
  adf_Max=_max_sensor_values[senN];
  adf=(adf_Min + adf_Max)/2;
  oled.text(0,0,"adf_Min : %d   ",adf_Min);
  oled.text(2,0,"adf_Max : %d   ",adf_Max);
  oled.text(4,0,"adf     : %d   ",adf);
  oled.show();
  while(ADC_read(senN)>adf){   // ADC_read(0)>2000  sensor(0) เจอ ดำ
    //คำสั่งวิ่งตามเส้น(ความเร็ว,KP,KI,KD)
    lineFollow_PID(RUN_PID_speed , RUN_PID_KP,  RUN_PID_KI,  RUN_PID_KD);
  }
  motor(1,0);
  motor(2,0);
}