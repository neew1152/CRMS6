void calibrateMinMax() {
  unsigned long timer = millis();
  for (byte i = 0; i < 8; i++) {
    sensor_min[i] = 1023;
    sensor_max[i] = 0;
  }
  // motorWrite(1000, 1000, 1000, 1000);
  while (1) {
    for (byte i = 0; i < 7; i++) {
      int sensor_value = adcRead(i);
      if (sensor_value < sensor_min[i]) sensor_min[i] = sensor_value;
      if (sensor_value > sensor_max[i]) sensor_max[i] = sensor_value;
    }
    if (millis() - timer > 3000) {
      motorStop();
      Serial.print("MIN: ");
      for (byte i = 0; i < 7; i++) {
        Serial.print(sensor_min[i]);
        if (i < 6) Serial.print(", ");
        else Serial.println();
      }
      Serial.print("MAX: ");
      for (byte i = 0; i < 7; i++) {
        Serial.print(sensor_max[i]);
        if (i < 6) Serial.print(", ");
        else Serial.println();
      }
      break;
    }
  }
  // saveCalibration();
}

void saveCalibration() {
  preferences.putBool("cal_saved", true);
  for (byte i = 0; i < 8; i++) {
    preferences.putInt(("s_min_" + String(i)).c_str(), sensor_min[i]);
    preferences.putInt(("s_max_" + String(i)).c_str(), sensor_max[i]);
  }
  Serial.println("Calibration saved to flash.");
}

void loadCalibration() {
  if (!preferences.getBool("cal_saved", false)) {
    Serial.println("No saved calibration found, using default values from Tuning.ino");
    return;
  }
  for (byte i = 0; i < 8; i++) {
    sensor_min[i] = preferences.getInt(("s_min_" + String(i)).c_str(), sensor_min[i]);
    sensor_max[i] = preferences.getInt(("s_max_" + String(i)).c_str(), sensor_max[i]);
  }
  Serial.println("Calibration loaded from flash.");
}

void readLine() {
  for (byte i = 0; i < 8; i++) {
    if (sensor_max[i] == sensor_min[i]) {
      line_value[i] = 100;
      continue;
    }
    line_value[i] = map(adcRead(i), sensor_min[i], sensor_max[i], 0, 100);
    if (line_value[i] < 0) line_value[i] = 0;
    else if (line_value[i] > 100) line_value[i] = 100;
  }
}

void ShowValue_Sensor_0_100() {
  lcdClear();
  while (1) {
    readLine();
    int num_sensor = 6;
    int sensor_values[num_sensor];          // สร้างตัวแปรแบบ Array เพื่อเก็บค่า Sensor
    for (int i = 0; i < num_sensor; i++) {  // วนลูปอ่านค่า Sensor ทั้งหมด 6 ตัว
      sensor_values[i] = line_value[i];     // นำค่า Sensor แต่ละตัวเก็บไว้ในตัวแปร
    }
    lcdDrawChart(sensor_values, num_sensor);  // แสดงกราฟค่าของ Sensor ทั้งหมด 8 ตัว การใช้งาน: lcdDrawChart(ค่าเซ็นเซอร์ [ตัวแปรแบบ Array], จำนวน Sensor)
  }
}

void ShowValue_Sensor_0_1000() {
  lcdClear();
  while (1) {
    int num_sensor = 4;
    int sensor_values[num_sensor];          // สร้างตัวแปรแบบ Array เพื่อเก็บค่า Sensor
    for (int i = 0; i < num_sensor; i++) {  // วนลูปอ่านค่า Sensor ทั้งหมด 6 ตัว
      sensor_values[i] = adcRead(i);        // นำค่า Sensor แต่ละตัวเก็บไว้ในตัวแปร
    }
    lcdDrawChart(sensor_values, num_sensor);  // แสดงกราฟค่าของ Sensor ทั้งหมด 8 ตัว การใช้งาน: lcdDrawChart(ค่าเซ็นเซอร์ [ตัวแปรแบบ Array], จำนวน Sensor)
  }
}

void ShowValue_Gyro() {
  setAngleOffset();
  lcdSetTextSize(2);
  lcdPrintText(32, 10, "IMU TEST", 0xf800);
  lcdSetTextSize(1);

  current_degree_P = 0;
  lcdPrintText(35, 60, "PITCH:", 0xffff);
  
  while (1) {
    float error_P = current_degree_P - angleRead(PITCH);
    if (error_P > 180) error_P -= 360;
    else if (error_P < -180) error_P += 360;
    
    lcdPrintText(85, 60, "       ", 0xffff);
    lcdPrintText(85, 60, String(error_P), 0xffff);
    delay(50);
  }
}

void check_switch() {
  if(switchRead(A) == 1 && switchRead(B) == 0) ShowValue_Sensor_0_1000();
  else if(switchRead(A) == 0 && switchRead(B) == 1) ShowValue_RGB();
  else if(switchRead(A) == 1 && switchRead(B) == 1) { while (1) config(); }
  drawBitmap(0, 0, logo, 160, 128);
}

void initSensor() {
  lcdClear();
  tft.setRotation(3);
  Wire1.begin(SDA1, SCL1);
  if (tcs.begin(TCS34725_ADDRESS, &Wire1)){};
  begin_servo();
}

void STOP() {
  motorStop();
  while (!switchRead(A) && !switchRead(B))
    ;
  delay(500);
}