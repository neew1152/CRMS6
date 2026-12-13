int bridgeTurnCount = 0;
//---------------------------
int Mode_Turn = 0; // 0 ซ้าย 1 ขวา
int Mode_bridge = 0; // 0 ตรง 1 หัก

void Bridge() {
  int min_speed = Bridge_min_speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;             // ความเร็วสูงสุด
  float kp = Bridge_kp;              // KP
  float kd = Bridge_kd;              // KD
  int ramp_up = Bridge_ramp_up;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = Bridge_ramp_down;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = Distance_Bridge_Up - elapsed_time;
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
    if (elapsed_time >= Distance_Bridge_Up * power_factor) {
      motorStop();
      state_Bridge = 1;
      BridgeFront();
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

void BridgeFront() {
  int min_speed = Bridge_min_speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;             // ความเร็วสูงสุด
  float kp = Bridge_kp;              // KP
  float kd = Bridge_kd;              // KD
  int ramp_up = Bridge_ramp_up;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = Bridge_ramp_down;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = Distance_Bridge_Down - elapsed_time;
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
    if (elapsed_time >= Distance_Bridge_Down * power_factor) {
      motorStop();
      if (state_Bridge == 1) Check_Color_Bridge();
      else Step = 1;
      break;
    }

    if (elapsed_time <= 700 * power_factor) {
      if (Mode_bridge != 0) {
        readLine();
        if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
          SetFront(15);
          BB(speedBack, Backword_ExitBridge);
          bridgeTurnCount++;
          // lcdClear();
          // lcdSetTextSize(2);
          // lcdPrintText(20, 50, "Turn#" + String(bridgeTurnCount), 0xffff);
          // delay(400);
          // -------------------------------------------------------------

          if (bridgeTurnCount % 2 == 1) {
            if (Mode_Turn == 0) spinDegree(-90);
            else spinDegree(90);
          } else {
            if (Mode_Turn == 0) spinDegree(90);
            else spinDegree(-90);
          }
          BridgeSide1();
          break;
        }

        if (line_value[0] <= 2 && line_value[3] >= 3) {
          motorWrite(50, 50, 0, 0);
        } else if (line_value[0] >= 3 && line_value[3] <= 2) {
          motorWrite(0, 0, 50, 50);
        }
        motorWrite(40, 40, 40, 40);
      } else {
        BridgeSide1();
      }
    } else {
      motorWrite(speed_left, speed_left, speed_right, speed_right);
    }
    previous_error = error;
  }
}

void BridgeSide1() {
  int min_speed = Bridge_min_speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;             // ความเร็วสูงสุด
  float kp = Bridge_kp;              // KP
  float kd = Bridge_kd;              // KD
  int ramp_up = Bridge_ramp_up;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = Bridge_ramp_down;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = Distance_Bridge_Down - elapsed_time;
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
    if (elapsed_time >= Distance_Bridge_Down * power_factor) {
      motorStop();
      if (state_Bridge == 1) Check_Color_Bridge();
      else Step = 1;
      break;
    }

    if (elapsed_time <= 700 * power_factor) {
      if (Mode_bridge != 0) {
        readLine();
        if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
          SetFront(15);
          BB(speedBack, Backword_ExitBridge);
          spinDegree(180);
          BridgeSide2();
          break;
        }

        if (line_value[0] <= 2 && line_value[3] >= 3) {
          motorWrite(50, 50, 0, 0);
          delay(100);
        } else if (line_value[0] >= 3 && line_value[3] <= 2) {
          motorWrite(0, 0, 50, 50);
          delay(100);
        }

        motorWrite(40, 40, 40, 40);
      } else {
        BridgeSide2();
      }
    } else {
      motorWrite(speed_left, speed_left, speed_right, speed_right);
    }
    previous_error = error;
  }
}

void BridgeSide2() {
  int min_speed = Bridge_min_speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;             // ความเร็วสูงสุด
  float kp = Bridge_kp;              // KP
  float kd = Bridge_kd;              // KD
  int ramp_up = Bridge_ramp_up;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = Bridge_ramp_down;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = Distance_Bridge_Down - elapsed_time;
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
    if (elapsed_time >= Distance_Bridge_Down * power_factor) {
      motorStop();
      if (state_Bridge == 1) Check_Color_Bridge();
      else Step = 1;
      break;
    }

    if (elapsed_time <= 700 * power_factor) {
      if (Mode_bridge != 0) {
        readLine();
        if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
          // SetFront(15);
          // BB(speedBack, Backword_ExitBridge);
          // if (Mode == 0) spinDegree(90);
          // else spinDegree(-90);
          // beep(100);
          FF(max_speed, Distance_Bridge_Down);
          Step = 1;
          break;
        }

        if (line_value[0] <= 2 && line_value[3] >= 3) {
          motorWrite(50, 50, 0, 0);
        } else if (line_value[0] >= 3 && line_value[3] <= 2) {
          motorWrite(0, 0, 50, 50);
        }
        motorWrite(40, 40, 40, 40);
      } else {
        FF(max_speed, Distance_Bridge_Down + 225);
      }
    } else {
      motorWrite(speed_left, speed_left, speed_right, speed_right);
    }
    previous_error = error;
  }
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
      BridgeFront();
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