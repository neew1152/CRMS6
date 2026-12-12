float last_distance = 0.0;

void readLine() {
  for (byte i = 0; i < 4; i++) {
    line_value[i] = map(adcRead(i), sensor_min[i], sensor_max[i], 0, 100);
    if (line_value[i] < 0) line_value[i] = 0;
    else if (line_value[i] > 100) line_value[i] = 100;
  }
}

void ShowValue_Sensor() {
  lcdClear();
  while (1) {
    int num_sensor = 4;
    int sensor_values[num_sensor];
    for (int i = 0; i < num_sensor; i++) {
      sensor_values[i] = adcRead(i);
    }
    lcdDrawChart(sensor_values, num_sensor);
    delay(100);
  }
}

void sonarLoop(void* pvParameters) {
  int TRIG_PIN = 25;
  int ECHO_PIN = 26;
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  while (1) {
    if (sonar_enable == 1) {
      digitalWrite(TRIG_PIN, LOW);
      delayMicroseconds(2);
      digitalWrite(TRIG_PIN, HIGH);
      delayMicroseconds(10);
      digitalWrite(TRIG_PIN, LOW);
      long duration = pulseIn(ECHO_PIN, HIGH);
      float distance = duration * 0.0343 / 2;
      last_distance = distance;
    }
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

float readSonar() {
  return last_distance;
}

float getThreshold(int sensitivity, float min_val, float max_val) {
  return max_val - (sensitivity / 100.0f) * (max_val - min_val);
}

void ShowDistanceSensor() {
  vTaskResume(sonarTaskHandle);
  sonar_enable = 1;
  delay(10);
  while (1) {
    Serial.print("Sonar: ");
    Serial.print(readSonar());
    Serial.println();
    delay(10);
  }
}

void ShowDistanceSensorLCD() {
  lcdClear();
  vTaskResume(sonarTaskHandle);
  sonar_enable = 1;
  delay(10);
  while (1) {
    lcdPrintText(20, 20, String(readSonar()) + "         ", 0xffff);
  }
}

void STOP() {
  motorStop();
  while (!switchRead(A) && !switchRead(B)) {
    delay(100);
  }
  setAngleOffset();
  current_degree = 0;
  delay(300);
}