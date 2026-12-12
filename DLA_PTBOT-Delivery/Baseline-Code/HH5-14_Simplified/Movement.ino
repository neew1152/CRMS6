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

  if (select == 'L') {
    spinDegree(-90);
  } else if (select == 'R') {
    spinDegree(90);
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

  if (select == 'L') {
    spinDegree(-90);
  }
  if (select == 'R') {
    spinDegree(90);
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
  if (select == 'L') {
    spinDegree(-90);
  }
  if (select == 'R') {
    spinDegree(90);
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

void Forward_40(float numblock) {
  int n = 470;                         //460
  if (numblock == 1) { FF(40, 670); }  //710
  else {
    FF(40, 680 + n * (numblock - 1));
  }
}

void Forward_40(float numblock, char select) {
  Forward_40(numblock);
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

void Forward_80(float numblock) {
  int n = 215;
  if (numblock == 1) {
    FF(80, 435);
  } else {
    FF(80, 440 + n * (numblock - 1));
  }
}

void Forward_80(float numblock, char select) {
  Forward_80(numblock);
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

void Forward_100(float numblock) {
  int n = 170;
  if (numblock == 1) {
    FF(100, 380);
  } else {
    FF(100, 390 + n * (numblock - 1));
  }
}

void Forward_100(float numblock, char select) {
  Forward_100(numblock);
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

void Backward_80(float numblock) {
  int n = 180;
  if (numblock == 1) {
    BB(80, 435);
  } else {
    BB_A(80, 440 + n * (numblock - 1));
  }
}

void Backward_80(float numblock, char select) {
  Backward_80(numblock);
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

void Backward_100(float numblock) {
  int n = 130;
  if (numblock == 1) {
    BB(100, 380);
  } else {
    BB_A(100, 380 + n * (numblock - 1));
  }
}

void Backward_100(float numblock, char select) {
  Backward_100(numblock);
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

void sppA(int relative_degree) {
  delay(50);
  int min_speed = 20;  // ความเร็วต่ำสุด
  int max_speed = 50;  // ความเร็วสูงสุด
  // float kp = 2.5;
  // float kd = 1.2;
  float kp = 2.0;
  float kd = 1.0;
  float small_angle_threshold = 10;  // หุ่นยนต์จะใช้ความเร็วต่ำสุดเมื่อเข้าใกล้องศาที่กำหนด
  float stop_threshold = 3.0;        // กำหนดความคลาดเคลื่อนที่ยอมรับได้

  unsigned long timer_turn = 0;
  float previous_error = 0;
  float target_degree = current_degree + relative_degree;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  while (1) {
    float current_angle = angleRead(YAW);
    float error = target_degree - current_angle;
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;
    float derivative = error - previous_error;
    int pd_value = (error * kp) + (derivative * kd);
    if (pd_value > max_speed) pd_value = max_speed;
    else if (pd_value < -max_speed) pd_value = -max_speed;
    if (error > stop_threshold && error < small_angle_threshold) {
      motorWrite(1, min_speed);
      motorWrite(2, -min_speed);
      timer_turn = millis();
    } else if (error < -stop_threshold && error > -small_angle_threshold) {
      motorWrite(1, -min_speed);
      motorWrite(2, min_speed);
      timer_turn = millis();
    } else if (error >= -stop_threshold && error <= stop_threshold) {
      motorStop();
      if (millis() - timer_turn >= 100) break;
    } else {
      motorWrite(1, pd_value);
      motorWrite(2, -pd_value);
      timer_turn = millis();
    }
    previous_error = error;
  }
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

void turnDegreeFront(int relative_degree, int Move) {
  Forward_60(0.1);
  delay(10);
  int min_speed = 35;              // ความเร็วต่ำสุดที่ล้อยังหมุนไหวตอนเก็บมุม
  int max_speed = 70;              // ความเร็วสูงสุดช่วงเข้าโค้ง
  float kp = 2.0;                  // เพิ่มให้ช่วงต้นพุ่งเต็ม 100 ไวๆ
  float kd = 4.0;                  // ช่วยเบรกก่อนถึงเป้า (ใช้กับคาบเวลา 10ms)
  float curve_ratio = 0.25;        // สัดส่วนล้อใน (0.25 = 25% ของล้อนอก) ปรับความกว้างโค้งตรงนี้
  float align_threshold = 20.0;    // เข้าใกล้เป้าระยะนี้จะตัดล้อในเป็น 0 เพื่อเก็บมุมให้ตรง
  float stop_threshold = 2.5;      // ยอมรับความคลาดเคลื่อน ±2.5 องศา (ของเดิม 8.0)
  unsigned long settle_time = 15;  // เช็กนิ่ง 15ms (ถ้าอยากให้ไหลเข้า Forward_60 ต่อเลยปรับเป็น 0)
  unsigned long timeout = 1500;    // กันค้างกรณีติดกำแพง (ms)

  float target_degree = current_degree + relative_degree;
  while (target_degree > 180) target_degree -= 360;
  while (target_degree < -180) target_degree += 360;
  current_degree = target_degree;

  float initial_error = target_degree - angleRead(YAW);
  while (initial_error > 180) initial_error -= 360;
  while (initial_error < -180) initial_error += 360;

  float previous_error = initial_error;
  float pd_output = 0;
  unsigned long last_pid_time = millis() - 10;
  unsigned long timer_turn = millis();
  unsigned long start_time = millis();

  while (1) {
    unsigned long now = millis();
    if (now - start_time > timeout) {
      motorWrite(1, 0);
      motorWrite(2, 0);
      break;
    }

    float current_angle = angleRead(YAW);
    float error = target_degree - current_angle;
    while (error > 180) error -= 360;
    while (error < -180) error += 360;

    // คำนวณ PD ทุกๆ 10ms เพื่อให้ค่า D นิ่งและเบรกแม่น
    if (now - last_pid_time >= 10) {
      float dt_scale = (now - last_pid_time) / 10.0;
      if (dt_scale <= 0) dt_scale = 1.0;
      float derivative = (error - previous_error) / dt_scale;
      pd_output = (error * kp) + (derivative * kd);
      previous_error = error;
      last_pid_time = now;
    }

    if (fabs(error) <= stop_threshold) {
      if (settle_time > 0) {
        motorWrite(1, 0);
        motorWrite(2, 0);
      }
      if (now - timer_turn >= settle_time) {
        break;
      }
    } else {
      timer_turn = now;

      // เช็กว่า PD ยังสั่งดันไปทิศเดียวกับ error อยู่ไหม (ถ้า D สั่งเบรกจนกลับขั้ว ให้ตัดไฟล้อ)
      bool same_dir = (error > 0 && pd_output > 0) || (error < 0 && pd_output < 0);
      if (!same_dir) {
        motorWrite(1, 0);
        motorWrite(2, 0);
      } else {
        int outer_speed = (int)fabs(pd_output);
        if (outer_speed > max_speed) outer_speed = max_speed;
        if (outer_speed < min_speed) outer_speed = min_speed;

        int inner_speed = 0;
        if (fabs(error) > align_threshold) {
          inner_speed = (int)(outer_speed * curve_ratio);
        }

        if (error > 0) {
          motorWrite(1, outer_speed);
          motorWrite(2, inner_speed);
        } else {
          motorWrite(1, inner_speed);
          motorWrite(2, outer_speed);
        }
      }
    }
  }
  if (Move == 1) {
    Forward_60(0.15);
  } else {
  }
}

void turnDegreeBack(int relative_degree, int Move) {
  Backward_60(0.1);
  delay(10);
  int min_speed = 45;  // ลดจาก 50 นิดหน่อยเพื่อเก็บมุมละเอียด (ถ้าไม่หมุนเพิ่มกลับเป็น 50)
  int max_speed = 70;  // เพิ่มจาก 70 ให้ไวขึ้น (ถ้าล้อไม่ปัดเพิ่มถึง 100 ได้)
  float kp = 2.2;
  float kd = 5.0;
  float curve_ratio = 0.25;  // สัดส่วนล้อในตอนถอยโค้ง
  float align_threshold = 20.0;
  float stop_threshold = 2.5;
  unsigned long settle_time = 25;  // ถอยโค้งจบแล้วหยุดเช็กนิ่ง 25ms
  unsigned long timeout = 1500;

  float target_degree = current_degree + relative_degree;
  while (target_degree > 180) target_degree -= 360;
  while (target_degree < -180) target_degree += 360;
  current_degree = target_degree;

  float initial_error = target_degree - angleRead(YAW);
  while (initial_error > 180) initial_error -= 360;
  while (initial_error < -180) initial_error += 360;

  float previous_error = initial_error;
  float pd_output = 0;
  unsigned long last_pid_time = millis() - 10;
  unsigned long timer_turn = millis();
  unsigned long start_time = millis();

  while (1) {
    unsigned long now = millis();
    if (now - start_time > timeout) {
      motorWrite(1, 0);
      motorWrite(2, 0);
      break;
    }

    float current_angle = angleRead(YAW);
    float error = target_degree - current_angle;
    while (error > 180) error -= 360;
    while (error < -180) error += 360;

    if (now - last_pid_time >= 10) {
      float dt_scale = (now - last_pid_time) / 10.0;
      if (dt_scale <= 0) dt_scale = 1.0;
      float derivative = (error - previous_error) / dt_scale;
      pd_output = (error * kp) + (derivative * kd);
      previous_error = error;
      last_pid_time = now;
    }

    if (fabs(error) <= stop_threshold) {
      motorWrite(1, 0);
      motorWrite(2, 0);
      if (now - timer_turn >= settle_time) {
        break;
      }
    } else {
      timer_turn = now;

      bool same_dir = (error > 0 && pd_output > 0) || (error < 0 && pd_output < 0);
      if (!same_dir) {
        motorWrite(1, 0);
        motorWrite(2, 0);
      } else {
        int outer_speed = (int)fabs(pd_output);
        if (outer_speed > max_speed) outer_speed = max_speed;
        if (outer_speed < min_speed) outer_speed = min_speed;

        int inner_speed = 0;
        if (fabs(error) > align_threshold) {
          inner_speed = (int)(outer_speed * curve_ratio);
        }

        if (error > 0) {
          motorWrite(1, -inner_speed);
          motorWrite(2, -outer_speed);
        } else {
          motorWrite(1, -outer_speed);
          motorWrite(2, -inner_speed);
        }
      }
    }
  }
  if (Move == 1) {
    Backward_60(0.15);
  } else {
  }
}