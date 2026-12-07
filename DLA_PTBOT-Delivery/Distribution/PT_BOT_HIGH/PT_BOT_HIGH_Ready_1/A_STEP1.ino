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

  // leaveStart();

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

void leaveStart() {
  // เดินออกจากกรอบแดง START
  while (1) {
    readLine();
    if (line_value[0] >= 10 || line_value[3] >= 10)  // เซ็นเซอร์หน้าซ้ายสุด และขวาสุด เจอพื้นขาวให้ออกจากลูป
      break;
    FF(70);
  }
  STEP1(ExitStart);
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

  float pitch_filtered = current_degree_P - angleRead(PITCH);
  if (pitch_filtered > 180) pitch_filtered -= 360;
  else if (pitch_filtered < -180) pitch_filtered += 360;
  float pitch_baseline = pitch_filtered;
  unsigned long pitch_stable_time = millis();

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

    float pitch_now = angleRead(PITCH);
    if (pitch_now > 180) pitch_now -= 360;
    else if (pitch_now < -180) pitch_now += 360;
    pitch_filtered = pitch_filtered * 0.75 + pitch_now * 0.25;

    if (millis() - pitch_stable_time < 15) {
      pitch_baseline = pitch_filtered;
    } else {
      float pitch_delta = pitch_filtered - pitch_baseline;
      if (pitch_delta > 180) pitch_delta -= 360;
      else if (pitch_delta < -180) pitch_delta += 360;

      if (fabs(pitch_delta) >= pitch_sensitivity) {
        motorStop();
        // FF(25, makingSure);
        // motorStop();
        delay(80);

        float pitch = angleRead(PITCH);
        float pitch_after = angleRead(PITCH);
        if (pitch_after > 180) pitch_after -= 360;
        else if (pitch_after < -180) pitch_after += 360;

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
          delay(200);
        } else {
          lcdPrintText(25, 50, "ChopSticks", 0xf800);
          // lcdSetTextSize(1);
          // lcdPrintText(25, 70, "  PitchA:  " + String(fabs(pitch_after)), 0xffff);
          // lcdPrintText(25, 80, "  PitchD:  " + String(fabs(pitch_delta)), 0xffff);
          // lcdPrintText(25, 90, "  Pitch:  " + String(pitch), 0xffff);
          // delay(500);
          ChopSticks();
          motorStop();
          delay(200);
        }
        lcdClear();
        break;
      }
    }

    readLine();
    if (line_value[1] <= LineMain && line_value[2] <= LineMain) {
      motorStop();
      BB(30, 225);
      motorStop();
      SetFront_moveToGround(20);
      char ground = moveToGround();
      if (ground == 'W' || ground == 'H') {
        motorWrite(20, 20, 20, 20);
        delay(50);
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
