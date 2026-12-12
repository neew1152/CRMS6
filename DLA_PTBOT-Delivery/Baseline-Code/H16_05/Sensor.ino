#define TCS34725_ADDRESS 0x29
#define TCS34725_COMMAND_BIT 0x80

SoftI2C SoftWire1(27, 14);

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
  sonar_enable=1;
  delay(10);
  while (1) {
    lcdPrintText(20,20,String(readSonar()) + "         ",0xffff);
  }
}
void CheckColLoop() {
  delay(100);
  while (1) {
    readColor('r');
    readColor('l');
  }
}
void write8(SoftI2C& wire, uint8_t reg, uint8_t value) {
  wire.beginTransmission(TCS34725_ADDRESS);
  wire.write(TCS34725_COMMAND_BIT | reg);
  wire.write(value);
  wire.endTransmission();
}

void write8(TwoWire& wire, uint8_t reg, uint8_t value) {
  wire.beginTransmission(TCS34725_ADDRESS);
  wire.write(TCS34725_COMMAND_BIT | reg);
  wire.write(value);
  wire.endTransmission();
}

uint16_t read16(SoftI2C& wire, uint8_t reg) {
  wire.beginTransmission(TCS34725_ADDRESS);
  wire.write(TCS34725_COMMAND_BIT | reg);
  wire.endTransmission();

  wire.requestFrom(TCS34725_ADDRESS, 2);
  uint16_t t = wire.read();
  t |= wire.read() << 8;
  return t;
}

uint16_t read16(TwoWire& wire, uint8_t reg) {
  wire.beginTransmission(TCS34725_ADDRESS);
  wire.write(TCS34725_COMMAND_BIT | reg);
  wire.endTransmission();

  wire.requestFrom(TCS34725_ADDRESS, 2);
  uint16_t t = wire.read();
  t |= wire.read() << 8;
  return t;
}

void initSensor(SoftI2C& wire) {
  write8(wire, 0x00, 0x01);
  delay(3);
  write8(wire, 0x00, 0x03);
  delay(3);
  write8(wire, 0x01, 0xD5);
}

void initSensor(TwoWire& wire) {
  write8(wire, 0x00, 0x01);
  delay(3);
  write8(wire, 0x00, 0x03);
  delay(3);
  write8(wire, 0x01, 0xD5);
}

void setupColorSensor() {
  SoftWire1.begin();
  Wire2.begin(4, 13);
  initSensor(SoftWire1);
  initSensor(Wire2);
}

void readRGB(SoftI2C& wire, int crgb[4]) {
  crgb[0] = read16(wire, 0x14);
  crgb[1] = read16(wire, 0x16);
  crgb[2] = read16(wire, 0x18);
  crgb[3] = read16(wire, 0x1A);
}

void readRGB(TwoWire& wire, int crgb[4]) {
  crgb[0] = read16(wire, 0x14);
  crgb[1] = read16(wire, 0x16);
  crgb[2] = read16(wire, 0x18);
  crgb[3] = read16(wire, 0x1A);
}

void setupSensor() {
  Wire2.begin(4, 13);
  initSensor(Wire2);
}

void calibrateCanColor() {
  int clear_color_left_cal;
  int clear_color_right_cal;
  int crgb[4];
  lift(0);
  while (!Serial)
    ;

  Serial.println("นำกระป๋องสีเหลืองวางที่มือด้านซ้าย แล้วกดปุ่ม B");
  while (!switchRead(A) && !switchRead(B))
    ;
  beep(50);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  delay(500);
  readRGB(SoftWire1, crgb);
  clear_color_left_cal = crgb[0];
  servoArmWrite(chanal_Gripper_Left, Open_Left);

  Serial.println("นำกระป๋องสีเหลืองวางที่มือด้านขวา แล้วกดปุ่ม B");
  while (!switchRead(A) && !switchRead(B))
    ;
  beep(50);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(500);
  readRGB(Wire2, crgb);
  clear_color_right_cal = crgb[0];
  servoArmWrite(chanal_Gripper_Right, Open_Right);

  Serial.printf("clear_color_left: %d\n", clear_color_left_cal);
  Serial.printf("clear_color_right: %d\n", clear_color_right_cal);
  beep(50);
  delay(50);
  beep(50);
  delay(50);
  lift(3);
}

char readColor(char gripper) {
  if (gripper == 'l') {
    int crgb[4];
    readRGB(SoftWire1, crgb);
    if (crgb[0] >= (clear_color_left - 500)) {
      tft.fillRect(0, 0, 80, 128, 0xffc0);
      return 'y';
    } else {
      if (crgb[1] > crgb[2]) {
        tft.fillRect(0, 0, 80, 128, 0xf800);
        return 'r';
      } else if (crgb[2] > crgb[1]) {
        tft.fillRect(0, 0, 80, 128, 0x1d40);
        return 'g';
      } else {
        tft.fillRect(0, 0, 80, 128, 0x0000);
        return 'u';
      }
    }
  } else if (gripper == 'r') {
    int crgb[4];
    readRGB(Wire2, crgb);
    if (crgb[0] >= (clear_color_right - 500)) {
      tft.fillRect(80, 0, 80, 128, 0xffc0);
      return 'y';
    } else {
      if (crgb[1] > crgb[2]) {
        tft.fillRect(80, 0, 80, 128, 0xf800);
        return 'r';
      } else if (crgb[2] > crgb[1]) {
        tft.fillRect(80, 0, 80, 128, 0x1d40);
        return 'g';
      } else {
        tft.fillRect(80, 0, 80, 128, 0x0000);
        return 'u';
      }
    }
  } else return 'u';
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
