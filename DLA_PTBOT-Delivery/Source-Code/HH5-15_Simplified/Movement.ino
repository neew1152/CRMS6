void FF(int speed) {
  int base_speed = speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 80;
  float kp = 2.8;
  float kd = 15.0;
  float error = current_degree - angleRead(YAW);
  if (error > 180) error -= 360;
  else if (error < -180) error += 360;
  float derivative = error - previous_error_forward;
  int pd_value = (error * kp) + (derivative * kd);
  if (pd_value > max_speed) pd_value = max_speed;
  else if (pd_value < -max_speed) pd_value = -max_speed;
  int speed_left = base_speed + pd_value;
  int speed_right = base_speed - pd_value;
  motorWrite(1, speed_left);
  motorWrite(2, speed_right);
  previous_error_forward = error;
}

void FF(int speed, float timer) {
  int min_speed = 15;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;
  float kp = 2.8;
  float kd = 15.0;
  int ramp_up = 250;    // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 200;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;
  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = timer - elapsed_time;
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
    motorWrite(1, speed_left);
    motorWrite(2, speed_right);
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
}

void FF(int speed, float timer, char select) {
  int min_speed = 15;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;
  float kp = 2.8;
  float kd = 15.0;
  int ramp_up = 250;    // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 200;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;
  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = timer - elapsed_time;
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
    motorWrite(1, speed_left);
    motorWrite(2, speed_right);
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
}

void BB(int speed) {
  int base_speed = speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 80;
  float kp = 2.8;
  float kd = 17.0;
  float error = current_degree - angleRead(YAW);
  if (error > 180) error -= 360;
  else if (error < -180) error += 360;
  float derivative = error - previous_error_forward;
  int pd_value = (error * kp) + (derivative * kd);
  if (pd_value > max_speed) pd_value = max_speed;
  else if (pd_value < -max_speed) pd_value = -max_speed;
  int speed_left = base_speed - pd_value;
  int speed_right = base_speed + pd_value;
  motorWrite(1, -speed_left);
  motorWrite(2, -speed_right);
  previous_error_forward = error;
}

void BB(int speed, float timer) {
  int min_speed = 15;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;
  float kp = 2.8;
  float kd = 17.0;
  int ramp_up = 200;    // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 250;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;
  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = timer - elapsed_time;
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
    int speed_left = current_speed - pd_value;
    int speed_right = current_speed + pd_value;
    motorWrite(1, -speed_left);
    motorWrite(2, -speed_right);
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
}

void BB(int speed, float timer, char select) {
  int min_speed = 15;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;
  float kp = 2.8;
  float kd = 17.0;
  int ramp_up = 200;    // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 250;  // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;
  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = timer - elapsed_time;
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
    int speed_left = current_speed - pd_value;
    int speed_right = current_speed + pd_value;
    motorWrite(1, -speed_left);
    motorWrite(2, -speed_right);
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
}

void SetFront(int speed) {
  previous_error_forward = 0;
  while (1) {
    readLine();
    if (line_value[0] <= 50 && line_value[1] <= 50) {
      motorStop();
      break;
    } else {
      if (line_value[0] <= 50) motorWrite(1, -15);
      else motorWrite(1, speed);
      if (line_value[1] <= 50) motorWrite(2, -15);
      else motorWrite(2, speed);
    }
  }
  delay(150);
  setAngleOffset();
  current_degree = 0;
}

void SetFront(int speed, float timer) {
  SetFront(speed);
  delay(10);
  motorTimeDegree(-speed, timer);
}

void SetFront(int speed, float timer, char select) {
  SetFront(speed, timer);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
}

void SetBack(int speed) {
  previous_error_forward = 0;
  while (1) {
    readLine();
    if (line_value[3] <= 50 && line_value[2] <= 50) {
      motorStop();
      break;
    } else {
      if (line_value[2] <= 50) motorWrite(2, 15);
      else motorWrite(2, -speed);
      if (line_value[3] <= 50) motorWrite(1, 15);
      else motorWrite(1, -speed);
    }
  }
  delay(150);
  setAngleOffset();
  current_degree = 0;
}

void SetBack(int speed, float timer) {
  SetBack(speed);
  delay(10);
  motorTimeDegree(speed, timer);
}

void SetBack(int speed, float timer, char select) {
  SetBack(speed, timer);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
}

void motorTimeDegree(int speed, float timer) {
  int min_speed = 15;          // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = abs(speed);  // ความเร็วสูงสุด
  float kp = 2.8;
  float kd = 15.0;
  int ramp_up = 0;             // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 0;           // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
  int current_speed = min_speed;
  unsigned long timer_forward = millis();
  float previous_error = 0;
  int speed_left, speed_right;
  while (1) {
    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time = timer - elapsed_time;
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
    if (speed >= 0) {
      speed_left = current_speed + pd_value;
      speed_right = current_speed - pd_value;
      motorWrite(1, speed_left);
      motorWrite(2, speed_right);
    } else if (speed < 0) {
      speed_left = current_speed - pd_value;
      speed_right = current_speed + pd_value;
      motorWrite(1, -speed_left);
      motorWrite(2, -speed_right);
    }
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
}

void Forward_40(float numblock) {
  int n = 470;
  if (numblock == 1) {
    FF(40, 670);
  } else {
    FF(40, 680 + n * (numblock - 1));
  }
}

void Forward_40(float numblock, char select) {
  Forward_40(numblock);
  delay(delayALL);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void Forward_60(float numblock) {
  int s = 515;
  int n = 305;
  if (numblock == 1) {
    FF(60, s);
  } else {
    FF(60, s + n * (numblock - 1));
  }
}

void Forward_60(float numblock, char select) {
  Forward_60(numblock);
  delay(delayALL);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void Backward_40(float numblock) {
  int n = 470;
  if (numblock == 1) {
    BB(40, 670);
  } else {
    BB(40, 680 + n * (numblock - 1));
  }
}

void Backward_40(float numblock, char select) {
  Backward_40(numblock);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void Backward_60(float numblock) {
  int s = 515;
  int n = 305;
  if (numblock == 1) {
    BB(60, s);
  } else {
    BB(60, s + n * (numblock - 1));
  }
}

void Backward_60(float numblock, char select) {
  Backward_60(numblock);
  delay(delayALL);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void spinDegree(int relative_degree) {
  motorStop();
  delay(10);
  const int min_speed = 20;              // ความเร็วต่ำสุดที่ล้อเริ่มหมุนได้จริงบนพื้นสนาม
  const int max_speed = 60;              // ความเร็วสูงสุดที่ 70
  const float kp = 3.5;                  // ความไวในการเข้าเป้า (แนะนำ 3.0 - 5.0)
  const float kd = 8.0;                  // ตัวช่วยเบรก (ลดลงจาก 15.0 เพราะแรงเฉื่อยที่ความเร็ว 70 น้อยลง)
  const float stop_threshold = 1.0;      // ความคลาดเคลื่อนที่ยอมรับได้ (องศา)
  const unsigned long sample_time = 10;  // คาบเวลาคำนวณ PD (10ms = 100Hz)

  float target_degree = current_degree + relative_degree;
  while (target_degree > 180) target_degree -= 360;
  while (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  float current_angle = angleRead(YAW);
  float previous_error = target_degree - current_angle;
  while (previous_error > 180) previous_error -= 360;
  while (previous_error < -180) previous_error += 360;

  unsigned long start_time = millis();
  unsigned long last_sample_time = start_time;
  unsigned long settle_timer = start_time;

  bool is_settling = false;
  int still_count = 0;
  float stall_boost = 0;

  while (1) {
    unsigned long now = millis();
    if (now - start_time > 2000) break;
    if (now - last_sample_time < sample_time) continue;
    last_sample_time = now;
    current_angle = angleRead(YAW);
    float error = target_degree - current_angle;
    while (error > 180) error -= 360;
    while (error < -180) error += 360;

    float derivative = error - previous_error;
    previous_error = error;
    if (fabs(derivative) < 0.08) {
      still_count++;
    } else {
      still_count = 0;
      stall_boost = 0;
    }
    if (fabs(error) <= stop_threshold && still_count >= 2) {
      motorStop();
      if (!is_settling) {
        is_settling = true;
        settle_timer = now;
      }
      if (now - settle_timer >= 40) break;
      continue;
    } else {
      is_settling = false;
    }
    float pd_value = (error * kp) + (derivative * kd);
    int current_max = max_speed;
    unsigned long elapsed = now - start_time;
    if (elapsed < 40) {
      current_max = map(elapsed, 0, 40, 35, max_speed);
    }
    if (pd_value > current_max) pd_value = current_max;
    else if (pd_value < -current_max) pd_value = -current_max;
    if (still_count >= 2 && fabs(pd_value) < min_speed) {
      if (still_count > 2) stall_boost += 2.0;
      float kick = min_speed + stall_boost;
      if (kick > current_max) kick = current_max;
      pd_value = (error > 0) ? kick : -kick;
    }
    int motor_pwm = (int)round(pd_value);
    motorWrite(1, motor_pwm);
    motorWrite(2, -motor_pwm);
  }
}