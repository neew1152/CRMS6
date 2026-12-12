void AutoStart2() {
  lcdClear();
  char buf[32];

  while (1) {
    Check_IMU();

    int kVal = knobRead();
    // lcdSetTextSize(1);
    // sprintf(buf, "Knob Val: %4d  ", kVal);
    // lcdPrintText(20, 70, buf, 0xFFFF);
    if (kVal <= 100) {
      lcdSetTextSize(2);
      lcdPrintText(20, 90, "MOVE LEFT  ", 0xF81F);
      lcdSetTextSize(1);
      lcdPrintText(20, 110, "Bridge_Mode 0  ", 0xF81F);
      Mode = 0;
      Bridge_Mode = 0;

    } else if (kVal <= 250) {
      lcdSetTextSize(2);
      lcdPrintText(20, 90, "MOVE RIGHT ", 0xF81F);
      lcdSetTextSize(1);
      lcdPrintText(20, 110, "Bridge_Mode 0  ", 0xF81F);
      Mode = 1;
      Bridge_Mode = 0;

    } else if (kVal <= 400) {
      lcdSetTextSize(2);
      lcdPrintText(20, 90, "MOVE LEFT  ", 0xF81F);
      lcdSetTextSize(1);
      lcdPrintText(20, 110, "Bridge_Mode 1  ", 0xF81F);
      Mode = 0;
      Bridge_Mode = 1;

    } else if (kVal <= 550) {
      lcdSetTextSize(2);
      lcdPrintText(20, 90, "MOVE RIGHT ", 0xF81F);
      lcdSetTextSize(1);
      lcdPrintText(20, 110, "Bridge_Mode 1  ", 0xF81F);
      Mode = 1;
      Bridge_Mode = 1;

    }
    if (switchRead(A) || switchRead(B)) {
      break;
    }
  }

  lcdClear();
  lcdSetTextSize(3);
  lcdPrintText(52, 52, "RUN", 0xf800);

  delay(gyroSettleDelay);
  setAngleOffset();
  current_degree = 0;
  current_degree_P = 0;
  FF(30, 400);  // เดินออกจากกรอบแดง START
  delay(100);
  beep(75);
  STEP2(ExitStart);  // เดิน 1 ช่อง หลังจากกรอบแดง START

  while (1) {
    if (Step == 0) {
      STEP2(WalkOneBlock);
    } else if (Step == 1) {
      if (Mode == 0) {
        spinDegree(-90);
      } else {
        spinDegree(90);
      }
      Step = 0;
    } else if (Step == 2) {
      if (Mode == 0) {
        spinDegree(90);
      } else {
        spinDegree(-90);
      }
      Step = 0;
    }
  }
}

void STEP2(float timer) {
  int min_speed = STEP1_min_speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;            // ความเร็วสูงสุด
  float kp = STEP1_kp;              // KP
  float kd = STEP1_kd;              // KD
  int ramp_up = STEP1_ramp_up;
  int ramp_down = STEP1_ramp_down;
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;
  int num = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = (elapsed_time < timer) ? (timer - elapsed_time) : 0;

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
    int speed_left = current_speed + pd_value;
    int speed_right = current_speed - pd_value;

    readLine();
    if (line_value[1] >= 50 && line_value[2] >= 50) {
      motorWrite(speed_left, speed_left, speed_right, speed_right);
    }
    if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
      motorStop();  // สั่งหยุดมอเตอร์ทันทีไม่ให้ทะลุเส้น
      // delay(20);

      unsigned long check_timer = millis();
      previous_error = 0;
      while (1) {
        unsigned long check_elapsed = millis() - check_timer;
        float err = current_degree - angleRead(YAW);
        if (err > 180) err -= 360;
        else if (err < -180) err += 360;
        int check_pd = (err * kp) + ((err - previous_error) * kd);
        motorWrite(min_speed + check_pd, min_speed + check_pd, min_speed - check_pd, min_speed - check_pd);
        previous_error = err;

        if (angleRead(PITCH) >= degree_ChS && angleRead(PITCH) <= degree_ChS + 10) {
          num = 1;
          motorStop();
          break;
        }

        if (angleRead(PITCH) >= degree_Br && angleRead(PITCH) <= degree_Br + 10) {
          num = 2;
          motorStop();
          break;
        }

        if (check_elapsed >= Distance_Check_ChopSticks * power_factor) {
          motorStop();
          break;
        }
      }

      // แยกการทำงานตามอุปสรรคที่พบ
      if (num == 1) {
        lcdClear();
        lcdPrintText(25, 35, "ChopSticks", 0xf800);
        ChopSticks();
        lcdClear();
        break;
      } else if (num == 2) {
        lcdClear();
        lcdPrintText(25, 35, "Bridge", 0xf800);
        Bridge();
        lcdClear();
        break;
      } else {
        motorStop();
        BB(30, 225);
        motorStop();
        SetFront_moveToGround(20);
        FF(20, Distance_color);
        motorStop();
        Check_Color();
        break;
      }
    }
    // else {
    //   motorWrite(speed_left, speed_left, speed_right, speed_right);
    // }

    // เดินครบเวลาที่กำหนด
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      Step = 1;
      break;
    }

    if (angleRead(PITCH) >= degree_ChS && angleRead(PITCH) <= degree_ChS + 10) {
      motorStop();
      delay(50);
      lcdClear();
      lcdPrintText(25, 50, "  Bridge  ", 0xf800);
      ChopSticks();
      lcdClear();
      break;
    } else if (angleRead(PITCH) >= degree_Br && angleRead(PITCH) <= degree_Br + 10) {
      motorStop();
      delay(50);
      lcdClear();
      lcdPrintText(25, 50, "ChopSticks", 0xf800);
      Bridge();
      lcdClear();
      break;
    }

    // เจออุปสรรค ขอบสะพาน
    if (line_value[6] >= BRIDGE_SIDE) {
      motorStop();
      beep(100);
      delay(100);
      BB(speedBack, Backword_ExitSide);
      Step = 2;
      break;
    }

    previous_error = error;
  }
}



//------------------------------------------------------
void AutoStart() {
  lcdClear();
  while (1) {
    Check_IMU();
    //---------------------------------------------
    // Show_CCC();

    if (knobRead() <= 25) {
      lcdSetTextSize(2);
      lcdPrintText(20, 100, "MOVE LEFT  ", 0xF81F);
      Mode = 0;
      if (knobRead() > 25) lcdClear();
    } else if (knobRead() >= 50) {
      lcdSetTextSize(2);
      lcdPrintText(20, 100, "MOVE RIGHT ", 0xF81F);
      Mode = 1;
      if (knobRead() < 50) lcdClear();
    } else if (knobRead() > 200 && knobRead() < 200) {
      drawBitmap(0, 0, logo, 160, 128);
      if (knobRead() < 200 || knobRead() > 200) lcdClear();
    }
    if (switchRead(A) || switchRead(B)) {
      break;
    }
  }
  lcdClear();
  lcdSetTextSize(3);
  lcdPrintText(52, 52, "RUN", 0xf800);

  delay(gyroSettleDelay);
  setAngleOffset();
  current_degree = 0;
  current_degree_P = 0;
  FF(30, 400);  // เดินออกจากกรอบแดง START
  delay(100);
  beep(75);
  STEP1(ExitStart);  // เดิน 1 ช่อง หลังจากกรอบแดง START

  while (1) {
    if (Step == 0) {
      STEP1(WalkOneBlock);
      // STOP();
    }

    else if (Step == 1) {
      if (Mode == 0) {
        spinDegree(-90);
      } else {
        spinDegree(90);
      }
      Step = 0;
    }

    else if (Step == 2) {
      if (Mode == 0) {
        spinDegree(90);
      } else {
        spinDegree(-90);
      }
      Step = 0;
    }
  }
}

void STEP1(float timer) {
  int min_speed = STEP1_min_speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;            // ความเร็วสูงสุด
  float kp = STEP1_kp;              // KP
  float kd = STEP1_kd;              // KD
  int ramp_up = STEP1_ramp_up;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = STEP1_ramp_down;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;

  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = (elapsed_time < timer) ? (timer - elapsed_time) : 0;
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

    float pitch_filtered = current_degree_P - angleRead(PITCH);
    if (pitch_filtered > 180) pitch_filtered -= 360;
    else if (pitch_filtered < -180) pitch_filtered += 360;
    float pitch_baseline = pitch_filtered;
    unsigned long pitch_stable_time = millis();

    float pitch_now = angleRead(PITCH);
    if (pitch_now > 180) pitch_now -= 360;
    else if (pitch_now < -180) pitch_now += 360;
    pitch_filtered = pitch_filtered * 0.75 + pitch_now * 0.25;

    float pitch = angleRead(PITCH);
    float pitch_after = current_degree_P - angleRead(PITCH);
    if (pitch_after > 180) pitch_after -= 360;
    else if (pitch_after < -180) pitch_after += 360;

    float pitch1 = current_degree_P - angleRead(PITCH);
    float pitch2 = pitch1;
    float pitch_delta = pitch1 - pitch2;
    if (pitch_delta > 180) pitch_delta -= 360;
    else if (pitch_delta < -180) pitch_delta += 360;

    if (millis() - pitch_stable_time < 25) {
      pitch_baseline = pitch_filtered;
    } else {

      if (pitch >= 358 || pitch1 >= pitch_sensitivity) {
        motorStop();
        // FF(25, makingSure);
        // motorStop();
        delay(80);

        lcdClear();
        lcdSetTextSize(2);
        if (fabs(pitch_delta) > pitch_threshold) {
          lcdPrintText(25, 50, "  Bridge  ", 0xf800);
          // lcdSetTextSize(1);
          // lcdPrintText(25, 70, "  PitchA:  " + String(fabs(pitch_after)), 0xffff);
          // lcdPrintText(25, 80, "  PitchD:  " + String(fabs(pitch_delta)), 0xffff);
          // lcdPrintText(25, 90, "  Pitch:  " + String(pitch), 0xffff);
          // delay(500);
          Bridge();
          motorStop();
        } else {
          lcdPrintText(25, 50, "ChopSticks", 0xf800);
          lcdSetTextSize(1);
          lcdPrintText(25, 70, "  PitchA:  " + String(fabs(pitch_after)), 0xffff);
          lcdPrintText(25, 80, "  PitchD:  " + String(fabs(pitch_delta)), 0xffff);
          lcdPrintText(25, 90, "  Pitch:  " + String(pitch), 0xffff);
          delay(500);
          ChopSticks();
          motorStop();
        }
        lcdClear();
        break;
      }
    }

    readLine();
    if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
      motorStop();
      delay(100);
      //--------------
      if (pitch >= 358 || pitch1 >= pitch_sensitivity) {
        motorStop();
        // FF(25, makingSure);
        // motorStop();
        lcdClear();
        lcdSetTextSize(2);
        if (fabs(pitch_after) > pitch_threshold) {
          lcdPrintText(25, 50, "  Bridge  ", 0xf800);
          // lcdSetTextSize(1);
          // lcdPrintText(25, 70, "  PitchA:  " + String(fabs(pitch_after)), 0xffff);
          // lcdPrintText(25, 80, "  PitchD:  " + String(fabs(pitch_delta)), 0xffff);
          // lcdPrintText(25, 90, "  Pitch:  " + String(pitch), 0xffff);
          // delay(500);
          Bridge();
          motorStop();
        } else {
          lcdPrintText(25, 50, "ChopSticks", 0xf800);
          lcdSetTextSize(1);
          lcdPrintText(25, 70, "  PitchA:  " + String(fabs(pitch_after)), 0xffff);
          lcdPrintText(25, 80, "  PitchD:  " + String(fabs(pitch_delta)), 0xffff);
          lcdPrintText(25, 90, "  Pitch:  " + String(pitch), 0xffff);
          delay(600);
          ChopSticks();
          motorStop();
        }
        lcdClear();
      }
      //-------------------
      BB(30, 225);
      motorStop();
      SetFront_moveToGround(20);
      char ground = moveToGround();
      if (ground == 'W' || ground == 'H') {
        motorWrite(20, 20, 20, 20);
        delay(55);
      }
      motorStop();
      Check_Color();
      break;
    } else {
      // ในกรณีเจอขาว ให้วิ่งตรงจนหมดเวลา
      motorWrite(speed_left, speed_left, speed_right, speed_right);
    }

    // เดินครบ 1 บล็อก ก็จะหยุดนิ่งและทำการเลี้ยว Step ต่อไป
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      Step = 1;
      break;
    }

    // เจออุปสรรค ขอบสะพาน
    if (line_value[6] >= BRIDGE_SIDE) {
      motorStop();
      beep(100);
      delay(100);
      BB(speedBack, Backword_ExitSide);
      Step = 2;
      break;
    }
    previous_error = error;
  }
}