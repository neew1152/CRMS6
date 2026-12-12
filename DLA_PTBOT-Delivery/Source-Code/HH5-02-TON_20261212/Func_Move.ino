void FF(int speed) {
  int base_speed = speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 80;      // ความเร็วสูงสุด
  float kp = 2.8;          // KP
  float kd = 15.0;         // KD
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
  int min_speed = 15;     // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;  // ความเร็วสูงสุด
  float kp = 2.8;         // KP
  float kd = 15.0;        // KD
  int ramp_up = 250;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 200;    // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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
  int min_speed = 15;     // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;  // ความเร็วสูงสุด
  float kp = 2.8;         // KP
  float kd = 15.0;        // KD
  int ramp_up = 250;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 200;    // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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

  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  } else if (select == 'l') {
    spinDegree_slow(-90);
  } else if (select == 'r') {
    spinDegree_slow(90);
  }
}

void FF_turn(int speed, unsigned long timer) {
  int min_speed = 70;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 70;  // ความเร็วสูงสุด
  float kp = 2.8;      // KP
  float kd = 15.0;     // KD
  int ramp_up = 0;     // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 0;   // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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
    // motorWrite(speed_left, speed_left, speed_right, speed_right);
    motorWrite(1, speed_left);
    motorWrite(2, speed_right);
    if (elapsed_time >= timer * power_factor) {
      //motorStop();
      break;
    }
    previous_error = error;
  }
}

void BB(int speed) {
  int base_speed = speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 80;      // ความเร็วสูงสุด
  float kp = 2.8;          // KP
  float kd = 17.0;         // KD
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
  int min_speed = 15;     // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;  // ความเร็วสูงสุด
  float kp = 2.8;         // KP
  float kd = 17.0;        // KD
  int ramp_up = 200;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 250;    // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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
  int min_speed = 15;     // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;  // ความเร็วสูงสุด
  float kp = 2.8;         // KP
  float kd = 17.0;        // KD
  int ramp_up = 200;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 250;    // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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

  if (select == 'L') {
    spinDegree(-90);
  }
  if (select == 'R') {
    spinDegree(90);
  }
  if (select == 'l') {
    spinDegree_slow(-90);
  }
  if (select == 'r') {
    spinDegree_slow(90);
  }
}

void BB_turn(int speed, unsigned long timer) {
  int min_speed = 70;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 70;  // ความเร็วสูงสุด
  float kp = 2.8;      // KP
  float kd = 17.0;     // KD
  int ramp_up = 0;     // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 0;   // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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
    // motorWrite(-speed_left, -speed_left, -speed_right, -speed_right);
    motorWrite(1, -speed_left);
    motorWrite(2, -speed_right);
    if (elapsed_time >= timer * power_factor) {
      //motorStop();
      break;
    }
    previous_error = error;
  }
}

void sf(short ti) {
  SetFront(25, ti);
}
void sb(short ti) {
  SetBack(25, ti);
}

void sf(short ti, char se) {
  SetFront(25, ti, se);
}
void sb(short ti, char se) {
  SetBack(25, ti, se);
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
  if (select == 'L') {
    spinDegree(-90);
  }
  if (select == 'R') {
    spinDegree(90);
  }
  if (select == 'l') {
    spinDegree_slow(-90);
  }
  if (select == 'r') {
    spinDegree_slow(90);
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
  delay(80);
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
  if (select == 'L') {
    spinDegree(-90);
  }
  if (select == 'R') {
    spinDegree(90);
  }
  if (select == 'l') {
    spinDegree_slow(-90);
  }
  if (select == 'r') {
    spinDegree_slow(90);
  }
}

void motorTimeDegree(int speed, float timer) {
  int min_speed = 15;          // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = abs(speed);  // ความเร็วสูงสุด
  float kp = 2.8;              // KP
  float kd = 15.0;             // KD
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
/////////////////////
void FF_A(int speed, float timer) {
  int min_speed = 40;     // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;  // ความเร็วสูงสุด
  float kp = 2.8;         // KP //3.5
  float kd = 12.0;        // KD //1.5
  int ramp_up = 300;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 400;    // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด //200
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
    // motorWrite(speed_left, speed_left, speed_right, speed_right);
    motorWrite(1, speed_left);
    motorWrite(2, speed_right);
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
}
void FF_A(int speed, float timer, char select) {
  FF_A(speed, timer);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  } else if (select == 'l') {
    turnDegreeFront(-90, 1);
  } else if (select == 'r') {
    turnDegreeFront(90, 1);
  }
  delay(delayALL);
}

void BB_A(int speed) {
  int base_speed = speed;  // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = 80;      // ความเร็วสูงสุด
  float kp = 2.8;          // KP 4.5
  float kd = 12.0;         // KD 1.5
  float error = current_degree - angleRead(YAW);
  if (error > 180) error -= 360;
  else if (error < -180) error += 360;
  float derivative = error - previous_error_forward;
  int pd_value = (error * kp) + (derivative * kd);
  if (pd_value > max_speed) pd_value = max_speed;
  else if (pd_value < -max_speed) pd_value = -max_speed;
  int speed_left = base_speed - pd_value;
  int speed_right = base_speed + pd_value;
  // motorWrite(-speed_left, -speed_left, -speed_right, -speed_right);
  motorWrite(1, -speed_left);
  motorWrite(2, -speed_right);
  previous_error_forward = error;
}

void BB_A(int speed, float timer) {
  int min_speed = 40;     // ความเร็วเริ่มต้น และความเร็วก่อนหยุด
  int max_speed = speed;  // ความเร็วสูงสุด
  float kp = 2.8;         // KP 4.5
  float kd = 12.0;        // KD 1.5
  int ramp_up = 200;      // หุ่นยนต์จะเริ่มวิ่งจากความเร็วต่ำสุดไปที่ความเร็วสูงสุดภายในเวลาที่กำหนด
  int ramp_down = 400;    // หุ่นยนต์จะวิ่งจากความเร็วสูงสุดไปที่ความเร็วต่ำสุดภายในเวลาที่กำหนดก่อนที่จะหยุด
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
    // motorWrite(-speed_left, -speed_left, -speed_right, -speed_right);
    motorWrite(1, -speed_left);
    motorWrite(2, -speed_right);
    if (elapsed_time >= timer * power_factor) {
      motorStop();
      break;
    }
    previous_error = error;
  }
}

void BB_A(int speed, float timer, char select) {
  BB_A(speed, timer);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  }
  if (select == 'R') {
    spinDegree(90);
  }
  if (select == 'l') {
    turnDegreeBack(-90, 1);
  }
  if (select == 'r') {
    turnDegreeBack(90, 1);
  }
  delay(delayALL);
}

// /////////////////////
// void MoveBlock40(float numblock) {
//   int n = 470;                         //460
//   if (numblock == 1) { FF(40, 670); }  //710
//   else {
//     FF(40, 680 + n * (numblock - 1));
//   }
// }
// void MoveBlock40(float numblock, char select) {
//   MoveBlock40(numblock);
//   delay(delayALL);
//   if (select == 'L') {
//     spinDegree(-90);
//   } else if (select == 'R') {
//     spinDegree(90);
//   } else if (select == 'l') {
//     sppA(-90);
//   } else if (select == 'r') {
//     sppA(90);
//   }
//   delay(delayALL);
// }
// void BackBlock40(float numblock) {
//   int n = 470;
//   if (numblock == 1) {
//     BB(40, 670);
//   } else {
//     BB(40, 680 + n * (numblock - 1));
//   }
// }
// void BackBlock40(float numblock, char select) {
//   BackBlock40(numblock);
//   if (select == 'L') {
//     spinDegree(-90);
//   } else if (select == 'R') {
//     spinDegree(90);
//   } else if (select == 'l') {
//     sppA(-90);
//   } else if (select == 'r') {
//     sppA(90);
//   }
//   delay(delayALL);
// }

// ///////////////////////////////////////////////////////////////////////
// void MoveBlock60(float numblock) {
//   int s = 525;
//   int n = 300;                       //320
//   if (numblock == 1) { FF(60, s); }  //540
//   else {
//     FF(60, s + n * (numblock - 1));
//   }
// }
// void MoveBlock60(float numblock, char select) {
//   MoveBlock60(numblock);
//   delay(delayALL);
//   if (select == 'L') {
//     spinDegree(-90);
//   } else if (select == 'R') {
//     spinDegree(90);
//   } else if (select == 'l') {
//     sppA(-90);
//   } else if (select == 'r') {
//     sppA(90);
//   }
//   delay(delayALL);
// }
// void BackBlock60(float numblock) {
//   int s = 510;
//   int n = 300;
//   if (numblock == 1) {
//     BB(60, s);
//   } else {
//     BB(60, s + n * (numblock - 1));
//   }
// }
// void BackBlock60(float numblock, char select) {
//   BackBlock60(numblock);
//   delay(delayALL);
//   if (select == 'L') {
//     spinDegree(-90);
//   } else if (select == 'R') {
//     spinDegree(90);
//   } else if (select == 'l') {
//     sppA(-90);
//   } else if (select == 'r') {
//     sppA(90);
//   }
//   delay(delayALL);
// }
// ///////////////////////////////////////////////////////////////////////
// void MoveBlock80(float numblock) {
//   int n = 215;
//   if (numblock == 1) {
//     FF(80, 435);
//   } else {
//     FF(80, 440 + n * (numblock - 1));
//   }
// }
// void MoveBlock80(float numblock, char select) {
//   MoveBlock80(numblock);
//   delay(delayALL);
//   if (select == 'L') {
//     spinDegree(-90);
//   } else if (select == 'R') {
//     spinDegree(90);
//   } else if (select == 'l') {
//     sppA(-90);
//   } else if (select == 'r') {
//     sppA(90);
//   }
//   delay(delayALL);
// }
// void BackBlock80(float numblock) {
//   int n = 180;
//   if (numblock == 1) {
//     BB(80, 435);
//   } else {
//     BB_A(80, 440 + n * (numblock - 1));
//   }
// }
// void BackBlock80(float numblock, char select) {
//   BackBlock80(numblock);
//   delay(delayALL);
//   if (select == 'L') {
//     spinDegree(-90);
//   } else if (select == 'R') {
//     spinDegree(90);
//   } else if (select == 'l') {
//     sppA(-90);
//   } else if (select == 'r') {
//     sppA(90);
//   }
//   delay(delayALL);
// }

///////////////////////////////////////////////////////////////////////
void MoveBlock100(float numblock) {
  int n = 170;
  if (numblock == 1) {
    FF(100, 380);
  } else {
    FF(100, 390 + n * (numblock - 1));
  }
}
void MoveBlock100(float numblock, char select) {
  MoveBlock100(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  } else if (select == 'l') {
    sppA(-90);
  } else if (select == 'r') {
    sppA(90);
  }
  delay(delayALL);
}
void BackBlock100(float numblock) {
  int n = 130;
  if (numblock == 1) {
    BB(100, 380);
  } else {
    BB_A(100, 380 + n * (numblock - 1));
  }
}
void BackBlock100(float numblock, char select) {
  BackBlock100(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  } else if (select == 'l') {
    sppA(-90);
  } else if (select == 'r') {
    sppA(90);
  }
  delay(delayALL);
}


//////////////////////////
///////////////////////////    speed 60   /////////////////////////////
void MoveBlock60(float numblock) {
  int s = 545;
  int n = 345;                        
  if (numblock == 1) { FF(60, s);}  
  else{
    FF(60, s + n * (numblock - 1));
  }
}
void MoveBlock60(float numblock, char select) {
  MoveBlock60(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') { 
    spinDegree(90);
  }
  delay(delayALL);
}
void BackBlock60(float numblock) {
  int s = 545;
  int n = 345;
  if (numblock == 1) {
    BB(60, s);
  } else {
    BB(60, s + n * (numblock - 1));
  }
}
void BackBlock60(float numblock, char select) {
  BackBlock60(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  }
  delay(delayALL);
}

////////////////////////     speed 80 (for speed)      ///////////////////////////
void MoveBlock80(float numblock) {
  int s = 455;
  int n = 240;                         
  if (numblock == 1) { FF(80, s);}  
  else{
    FF(80, s + n * (numblock - 1));
  }
}
void MoveBlock80(float numblock, char select) {
  MoveBlock80(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') { 
    spinDegree(90);
  }
  delay(delayALL);
}
void BackBlock80(float numblock) {
  int s = 455;
  int n = 240;
  if (numblock == 1) {
    BB(80, s);
  } else {
    BB(80, s + n * (numblock - 1));
  }
}
void BackBlock80(float numblock, char select) {
  BackBlock80(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  }
  delay(delayALL);
}

void MoveBlock40(float numblock) {
  int s = 680;
  int n = 510;                         
  if (numblock == 1) { FF(40, s);}  
  else{
    FF(40, s + n * (numblock - 1));
  }
}
void MoveBlock40(float numblock, char select) {
  MoveBlock40(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') { 
    spinDegree(90);
  }
  delay(delayALL);
}
void BackBlock40(float numblock) {
  int s = 680;
  int n = 510;
  if (numblock == 1) {
    BB(40, s);
  } else {
    BB(40, s + n * (numblock - 1));
  }
}
void BackBlock40(float numblock, char select) {
  BackBlock40(numblock);
  delay(delayALL);
  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
  }
  delay(delayALL);
}