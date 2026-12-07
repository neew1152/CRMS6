int Enable_Color_Bridge = 1;  
// 1 = "ไม่มีสีบนสะพาน" (ตัดระบบเช็คสีทิ้ง 100% ไม่จูนสี ไม่หยุดอ่านสี)
// 0 = มีสีบนสะพาน (วิ่งลงสะพานให้สุดก่อน แล้วค่อยเช็คสี)

int bridgeTurnCount = 0;
void Bridge() {
  int min_speed = Bridge_min_speed;
  int max_speed = speed;
  float kp = Bridge_kp;
  float kd = Bridge_kd;
  int ramp_up = Bridge_ramp_up;
  int ramp_down = Bridge_ramp_down;
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  // --- ช่วงที่ 1: วิ่งขึ้นสะพาน ---
  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = (elapsed_time < Distance_Bridge_Up * power_factor) ? (Distance_Bridge_Up * power_factor - elapsed_time) : 0;

    if (elapsed_time <= ramp_up) {
      current_speed = min_speed + (float)elapsed_time / ramp_up * (max_speed - min_speed);
    } else if (remaining_time <= ramp_down) {
      current_speed = min_speed + (float)remaining_time / ramp_down * (max_speed - min_speed);
      if (current_speed < min_speed) current_speed = min_speed;
    } else {
      current_speed = max_speed;
    }

    float error = current_degree - angleRead(YAW);
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;
    float derivative = error - previous_error;
    int pd_value = (error * kp) + (derivative * kd);
    if (pd_value > max_speed) pd_value = max_speed;
    else if (pd_value < -max_speed) pd_value = -max_speed;

    // ประคองแนวตรงบนสะพาน
    readLine();
    if (line_value[0] <= 2 && line_value[3] >= 3) {
      motorWrite(current_speed + 20, current_speed + 20, current_speed - 20, current_speed - 20);
    } else if (line_value[0] >= 3 && line_value[3] <= 2) {
      motorWrite(current_speed - 20, current_speed - 20, current_speed + 20, current_speed + 20);
    } else {
      motorWrite(current_speed + pd_value, current_speed + pd_value, current_speed - pd_value, current_speed - pd_value);
    }
    previous_error = error;

    // วิ่งจนถึงยอดสะพาน
    if (elapsed_time >= Distance_Bridge_Up * power_factor) {
      motorStop();
      delay(80);
      break;
    }
  }

  // --- ช่วงที่ 2: ตัดสินใจทิศทาง ---
  if (Bridge_Mode == 0) {
    // [บังคับสะพานตรง]: ไม่ตรวจเส้นดำใดๆ ทั้งสิ้น พุ่งตรงลงสะพานทันที
    Bridge_Straight_Down();
  } 
  else if (Bridge_Mode == 1) {
    // [บังคับเลี้ยว]
    Bridge_Turn_Routine();
  } 
  else if (Bridge_Mode == 2) {
    // [โหมด Auto]: เดินหน้าเพิ่มอีกนิดให้ตัวหุ่นแบนราบกับยอดสะพานก่อนตรวจ
    FF(Bridge_min_speed, 120); 
    motorStop();
    delay(50);

    bool is_turn_bridge = false;
    int black_line_detected = 0;

    for (int i = 0; i < 15; i++) {
      readLine();
      if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
        black_line_detected++;
      }
      delay(10);
    }

    if (black_line_detected >= 12) { // ต้องดำสนิทจริงๆ เท่านั้น
      is_turn_bridge = true;
    }

    if (!is_turn_bridge) {
      Bridge_Straight_Down();
    } else {
      Bridge_Turn_Routine();
    }
  }
}

// ==============================================================
// 3. ฟังก์ชันสะพานตรง: วิ่งลงสะพาน
// ==============================================================
void Bridge_Straight_Down() {
  int min_speed = Bridge_min_speed;
  int max_speed = speed;
  float kp = Bridge_kp;
  float kd = Bridge_kd;
  int ramp_down = Bridge_ramp_down;
  int current_speed = max_speed;
  unsigned long timer_down = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_down;
    unsigned long remaining_time = (elapsed_time < Distance_Bridge_Down * power_factor) ? (Distance_Bridge_Down * power_factor - elapsed_time) : 0;

    if (remaining_time <= ramp_down) {
      current_speed = min_speed + (float)remaining_time / ramp_down * (max_speed - min_speed);
      if (current_speed < min_speed) current_speed = min_speed;
    } else {
      current_speed = max_speed;
    }

    float error = current_degree - angleRead(YAW);
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;
    int pd_value = (error * kp) + ((error - previous_error) * kd);

    readLine();
    if (line_value[0] <= 2 && line_value[3] >= 3) {
      motorWrite(current_speed + 20, current_speed + 20, current_speed - 20, current_speed - 20);
    } else if (line_value[0] >= 3 && line_value[3] <= 2) {
      motorWrite(current_speed - 20, current_speed - 20, current_speed + 20, current_speed + 20);
    } else {
      motorWrite(current_speed + pd_value, current_speed + pd_value, current_speed - pd_value, current_speed - pd_value);
    }
    previous_error = error;

    // ลงสะพานเสร็จสมบูรณ์
    if (elapsed_time >= Distance_Bridge_Down * power_factor) {
      motorStop();
      delay(50);

      // ตรวจสอบเงื่อนไขสี
      if (Enable_Color_Bridge == 1) {
        // ไม่มีสีบนสะพาน -> จบงานทันที ข้ามไป Step ถัดไป ไม่แตะต้องฟังก์ชันสีเด็ดขาด
        Step = 1;
      } else {
        // มีสีบนสะพาน -> เช็คสีที่พื้นราบ
        Check_Color_Bridge();
      }
      break;
    }
  }
}

// ==============================================================
// 4. ฟังก์ชันสะพานเลี้ยว
// ==============================================================
void Bridge_Turn_Routine() {
  motorStop();
  delay(50);
  SetFront(15);
  BB(speedBack, Backword_ExitBridge);
  motorStop();
  delay(50);

  readLine();
  int turn_angle = 90;
  if (line_value[6] >= BRIDGE_SIDE || line_value[0] < line_value[3]) {
    turn_angle = -90;  // ซ้าย
  } else {
    turn_angle = 90;   // ขวา
  }

  spinDegree(turn_angle);
  motorStop();
  delay(50);

  FF(speed, 350); 

  spinDegree(turn_angle > 0 ? 90 : -90); 
  motorStop();
  delay(50);

  Bridge_Straight_Down(); 
}

void Check_Color_Bridge() {
  while (true) {
    // สีแดง
    if (color() == 'R') {
      lcdClear();
      tft.fillScreen(ST77XX_RED);
      SentBoxRed();
      C1 = 1;
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      check_cube();
      SetFront(15);
      spinDegree(-180);
      lcdClear();
      lcdPrintText(25, 50, "  Bridge  ", 0xf800);
      Bridge_Back();
      break;
    }

    // สีเขียว
    if (color() == 'G') {
      lcdClear();
      tft.fillScreen(ST77XX_GREEN);
      SentBoxGreen();
      while (1) {
        readLine();
        BB(20);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      C2 = 1;
      check_cube();
      SetFront_moveToGround(15);
      motorTimeDegree(20, 100);
      spinDegree(-180);
      lcdClear();
      lcdPrintText(25, 50, "  Bridge  ", 0xf800);
      Bridge_Back();
      break;
    }

    // สีน้ำเงิน
    if (color() == 'B') {
      lcdClear();
      tft.fillScreen(ST77XX_BLUE);
      SentBoxBlue();
      C3 = 1;
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      check_cube();
      SetFront(15);
      spinDegree(-180);
      lcdClear();
      lcdPrintText(25, 50, "  Bridge  ", 0xf800);
      Bridge_Back();
      break;
    }

    // สีเหลือง
    readLine();
    if (color() == 'Y' && line_value[0] <= 50 && line_value[1] <= 50 && line_value[2] <= 50 && line_value[3] <= 50) {
      lcdClear();
      tft.fillScreen(ST77XX_YELLOW);
      SentBoxYellow();
      C4 = 1;
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      check_cube();
      SetFront(15);
      spinDegree(-180);
      lcdClear();
      lcdPrintText(25, 50, "  Bridge  ", 0xf800);
      Bridge_Back();
      break;
    }

    // สีอื่นๆ
    else {
      Step = 1;
      break;
    }
  }
}

void Bridge_Back() {
  int min_speed = 15;            // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = Speed_Bridge;  // ความเร็วสูงสุด
  float kp = 3.5;                // KP
  float kd = 0.1;                // KD
  int ramp_up = 50;              // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 50;            // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = Distance_Bridge_Up_Back - elapsed_time;
    if (elapsed_time <= ramp_up) {
      current_speed = min_speed + (float)elapsed_time / ramp_up * (max_speed - min_speed);
    } else if (remaining_time <= ramp_down) {
      current_speed = min_speed + (float)remaining_time / ramp_down * (max_speed - min_speed);
      if (current_speed < min_speed) current_speed = min_speed;
    } else current_speed = max_speed;
    float error = current_degree - angleRead(YAW);
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;
    float derivative = error - previous_error;
    int pd_value = (error * kp) + (derivative * kd);
    if (pd_value > max_speed) pd_value = max_speed;
    else if (pd_value < -max_speed) pd_value = -max_speed;
    int speed_left = current_speed + pd_value;
    int speed_right = current_speed - pd_value;

    readLine();
    if (elapsed_time >= Distance_Bridge_Up_Back * power_factor) {
      motorStop();
      state_Bridge = 0;
      // BridgeFront();
      break;
    }

    if (line_value[0] <= 2 && line_value[3] >= 3) {
      motorWrite(50, 50, 0, 0);
    } else if (line_value[0] >= 3 && line_value[3] <= 2) {
      motorWrite(0, 0, 50, 50);
    }
    motorWrite(speed_left, speed_left, speed_right, speed_right);
    previous_error = error;
  }
}