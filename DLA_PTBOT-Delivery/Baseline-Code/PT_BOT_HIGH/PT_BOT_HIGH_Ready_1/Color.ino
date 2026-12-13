const byte COLOR_COUNT = 7;
const byte COLOR_HOLE = 2;
struct ColorSample {
  float r;
  float g;
  float b;
  const char *name;
};

ColorSample samples[COLOR_COUNT] = {
  //  R     G     B
  { 0.45, 0.36, 0.22, "ขาว" },
  { 0.50, 0.35, 0.20, "เส้นดำ" },
  { 0.53, 0.33, 0.20, "หลุมดำ" },
  { 0.81, 0.15, 0.16, "แดง" },
  { 0.36, 0.50, 0.30, "เขียว" },
  { 0.40, 0.35, 0.45, "น้ำเงิน" },
  { 0.53, 0.37, 0.14, "เหลือง" }
};

bool readRGBAverage(float &r_norm, float &g_norm, float &b_norm, int sample_count) {
  float sum_r = 0, sum_g = 0, sum_b = 0;
  int valid_count = 0;

  for (int i = 0; i < sample_count; i++) {
    uint16_t r, g, b, c;
    tcs.getRawData(&r, &g, &b, &c);
    if (c > 0) {
      sum_r += (float)r / c;
      sum_g += (float)g / c;
      sum_b += (float)b / c;
      valid_count++;
    }
    delay(rgbSampleDelay);
  }

  if (valid_count == 0) return false;

  r_norm = sum_r / valid_count;
  g_norm = sum_g / valid_count;
  b_norm = sum_b / valid_count;
  return true;
}

float last_r_norm = 0, last_g_norm = 0, last_b_norm = 0;
String last_color_name = "";

bool blueFloorMatch() {
  byte match_count = 0;
  for (byte i = 0; i < 4; i++) {
    if (abs(adcRead(i) - sensor_blue[i]) <= sensor_blue_tolerance) match_count++;
  }
  return match_count >= 2;
}


char color() {
  delay(timeCheckColor);
  float r_norm, g_norm, b_norm;
  if (!readRGBAverage(r_norm, g_norm, b_norm, 1)) return 'U';

  String color = detectColorByDistance(r_norm, g_norm, b_norm);
  if (color == "แดง") return 'R';
  else if (color == "เขียว") return 'G';
  else if (color == "น้ำเงิน") return 'B';
  else if (color == "เหลือง") return 'Y';
  else if (color == "ขาว") return 'W';
  else if (color == "หลุมดำ") return 'H';
  else return 'U';
}

char moveToGround() {
  delay(timeCheckColor);
  float r_norm, g_norm, b_norm;
  if (!readRGBAverage(r_norm, g_norm, b_norm, 1)) return 'U';

  String color = detectColorByDistance(r_norm, g_norm, b_norm);
  if (color == "แดง") return 'R';
  else if (color == "เขียว") return 'G';
  else if (color == "น้ำเงิน") return 'B';
  else if (color == "เหลือง") return 'Y';
  else if (color == "ขาว") return 'W';
  else if (color == "หลุมดำ") return 'H';
  else return 'U';
}

char detectColorRetry() {
  char result = 'U';
  for (int attempt = 0; attempt <= colorCheckRetries; attempt++) {
    result = color();
    if (result == 'R' || result == 'G' || result == 'B' || result == 'Y') {
      return result;
    }
  }
  return result;
}

void Check_Color() {
  lcdClear();
  while (true) {
    readLine();
    // สีแดง
    if (color() == 'R') {
      lcdClear();
      tft.fillScreen(ST77XX_RED);
      // Check_CCC();
      while (1) {
        readLine();
        BB(speedBack_Color);
        if (line_value[1] >= LineColor && line_value[2] >= LineColor) {
          motorStop();
          break;
        }
      }
      delay(50);
      SentBoxRed();
      C1 = 1;
      SetFront(20);
      BB(speedBack, 150);
      check_cube();
      spinDegree(-180);
      STEP1(WalkOneBlock_ColorExit);
      lcdClear();
      Step = 1;
      break;
    }

    // สีเขียว
    else if (color() == 'G') {
      lcdClear();
      tft.fillScreen(ST77XX_GREEN);
      // Check_CCC();
      while (1) {
        readLine();
        BB(speedBack_Color);
        if (line_value[1] >= LineColor && line_value[2] >= LineColor) {
          motorStop();
          break;
        }
      }
      delay(50);
      SentBoxGreen();
      C2 = 1;
      SetFront(20);
      BB(speedBack, 150);
      check_cube();
      spinDegree(-180);
      STEP1(WalkOneBlock_ColorExit);
      lcdClear();
      Step = 1;
      break;
    }

    // สีน้ำเงิน
    else if (color() == 'B') {
      lcdClear();
      tft.fillScreen(ST77XX_BLUE);
      // Check_CCC();
      while (1) {
        readLine();
        BB(speedBack_Color);
        if (line_value[1] >= LineColor && line_value[2] >= LineColor) {
          motorStop();
          break;
        }
      }
      delay(50);
      SentBoxBlue();
      C3 = 1;
      SetFront(20);
      BB(speedBack, 150);
      check_cube();
      spinDegree(-180);
      STEP1(WalkOneBlock_ColorExit);
      lcdClear();
      Step = 1;
      break;
    }

    // สีเหลือง
    else if (color() == 'Y') {
      lcdClear();
      tft.fillScreen(ST77XX_YELLOW);
      // Check_CCC();
      while (1) {
        readLine();
        BB(speedBack_Color);
        if (line_value[1] >= LineColor && line_value[2] >= LineColor) {
          motorStop();
          break;
        }
      }
      delay(50);
      SentBoxYellow();
      C4 = 1;
      SetFront(20);
      BB(speedBack, 150);
      check_cube();
      spinDegree(-180);
      STEP1(WalkOneBlock_ColorExit);
      lcdClear();
      Step = 1;
      break;
    }

    // สีอื่นๆ
    else {
      // Show_CCC();
      if (color() == 'H') {beep(100); BB(speedBack, Backword_ExitLineBlack + Backword_ExitBlackhole);}
      else {BB(speedBack, Backword_ExitLineBlack);}
      Step = 2;
      break;
    }
  }
}

void check_cube() {
  // drawBitmap(0, 0, logo, 160, 128);

  // lcdClear();
  // lcdSetTextSize(1);
  // lcdPrintText(10, 20, "NO COLOR - DEBUG:", 0xffe0);
  // lcdPrintText(10, 40, "match: " + last_color_name, 0xffff);
  // lcdPrintText(10, 55, "R=" + String(last_r_norm), 0xf800);
  // lcdPrintText(10, 70, "G=" + String(last_g_norm), 0x07e0);
  // lcdPrintText(10, 85, "B=" + String(last_b_norm), 0x001f);
  if (C1 == 1 && C2 == 1 && C3 == 1 && C4 == 1)
    ServoFlag();
}

void ShowValue_RGB() {
  lcdClear();
  lcdSetTextSize(2);
  lcdPrintText(20, 10, "CHECK COLOR", 0xf800);
  lcdSetTextSize(1);
  while (1) {
    float r_norm, g_norm, b_norm;
    readRGBAverage(r_norm, g_norm, b_norm, rgbSampleCount);

    String color = detectColorByDistance(r_norm, g_norm, b_norm);

    lcdPrintText(20, 40, "sensor R =      ", 0xffff);
    lcdPrintText(95, 40, String(r_norm), 0xffff);
    lcdPrintText(20, 60, "sensor G =      ", 0xffff);
    lcdPrintText(95, 60, String(g_norm), 0xffff);
    lcdPrintText(20, 80, "sensor B =      ", 0xffff);
    lcdPrintText(95, 80, String(b_norm), 0xffff);
    if (switchRead(A) == 1) {
      lcdClear();
      break;
    }
    if (switchRead(B) == 1) Show_Color();
  }
}

void Show_Color() {
  lcdClear();
  delay(500);
  while (1) {
    delay(50);
    if (color() == 'R') tft.fillScreen(ST77XX_RED);
    else if (color() == 'G') tft.fillScreen(ST77XX_GREEN);
    else if (color() == 'B') tft.fillScreen(ST77XX_BLUE);
    else if (color() == 'Y') tft.fillScreen(ST77XX_YELLOW);
    else if (color() == 'W') tft.fillScreen(ST77XX_WHITE);
    else if (color() == 'H') tft.fillScreen(ST77XX_BLACK);
    else if (color() == 'U') tft.fillScreen(ST77XX_BLACK);
    if (switchRead(A) == 1) {
      lcdClear();
      break;
    }
    if (switchRead(B) == 1) ShowValue_RGB();
  }
}

void Check_IMU() {
  readLine();
  lcdSetTextSize(1.5);
  float error = angleRead(YAW);
  float error_P = angleRead(PITCH);
  float error_R = angleRead(ROLL);
  float LL6 = line_value[6];
  lcdPrintText(45, 10, "IMU TEST", 0xf800);
  lcdPrintText(40, 30, "ROLL:" + String(error_R), 0xffff);
  lcdPrintText(40, 40, "PITCH:" + String(error_P), 0xffff);
  lcdPrintText(40, 50, "YAW:" + String(error), 0xffff);
  lcdPrintText(40, 65, "L6:" + String(LL6), 0xffff);
  //---------------------------------------------
}

void Show_CCC() {
  lcdSetTextSize(1.5);
  float r_norm, g_norm, b_norm;
  readRGBAverage(r_norm, g_norm, b_norm, 1);
  lcdPrintText(45, 10, "COLOR", 0xf800);
  lcdPrintText(40, 30, "R =" + String(r_norm), 0xf800);
  lcdPrintText(40, 50, "G =" + String(g_norm), 0x07e0);
  lcdPrintText(40, 70, "B =" + String(b_norm), 0x001f);
  if (color() == 'R') {
    lcdPrintText(40, 90, "C =R     ", 0x07FF);
  } else if (color() == 'G') {
    lcdPrintText(40, 90, "C =G     ", 0x07FF);
  } else if (color() == 'B') {
    lcdPrintText(40, 90, "C =B     ", 0x07FF);
  } else if (color() == 'Y') {
    lcdPrintText(40, 90, "C =Y     ", 0x07FF);
  } else if (color() == 'W') {
    lcdPrintText(40, 90, "C =W     ", 0x07FF);
  } else if (color() == 'H') {
    lcdPrintText(40, 90, "C =H     ", 0x07FF);
  } else {
    lcdPrintText(40, 90, "C =None   ", 0x07FF);
  }
}

// เปรียบเทียบค่าสีจาก Lookup Table
String detectColorByDistance(float r, float g, float b) {
  float minDistance = 9999;
  const char *closest = "ไม่ทราบสี";

  for (byte i = 0; i < COLOR_COUNT; i++) {
    if (i == COLOR_HOLE) continue;  // หลุมดำเช็คจากเซนเซอร์เส้นแล้ว ไม่ต้องเทียบ RGB ซ้ำ
    float dr = r - samples[i].r;
    float dg = g - samples[i].g;
    float db = b - samples[i].b;
    float distance = sqrt(dr * dr + dg * dg + db * db);

    if (distance < minDistance) {
      minDistance = distance;
      closest = samples[i].name;
    }
  }

  return String(closest);
}