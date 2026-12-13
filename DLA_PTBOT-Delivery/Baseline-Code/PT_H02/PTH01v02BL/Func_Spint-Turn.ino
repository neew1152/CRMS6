int max_speedSpin, stop_threshold_SpinLeft, stop_threshold_SpinRigth, stop_threshold_Spin180;

void spinDegree(int relative_degree) {
  motorStop();
  delay(100);
  int min_speed = 15;                // ความเร็วต่ำสุด
  int max_speed = max_speedSpin;     // ความเร็วสูงสุด
  float kp = 0;
  float kd = 0;
  float small_angle_threshold = 20;  // หุ่นยนต์จะใช้ความเร็วต่ำสุดเมื่อเข้าใกล้องศาที่กำหนด
  float stop_threshold = 0;
  if (relative_degree == -90) {
    kp = 1.0;
    kd = 4.0;
    stop_threshold = stop_threshold_SpinLeft;
  }
  else if (relative_degree == 90) {
    kp = 1.0;
    kd = 4.0;
    stop_threshold = stop_threshold_SpinRigth;
  }
  if (relative_degree == -180) {
    kp = 0.8;
    kd = 5.0;
    stop_threshold = stop_threshold_Spin180;
  }
  else if (relative_degree == 180) {
    kp = 0.8;
    kd = 5.0;
    stop_threshold = stop_threshold_Spin180;
  }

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
      motorWrite(min_speed, min_speed, -min_speed, -min_speed);
    } else if (error < -stop_threshold && error > -small_angle_threshold) {
      motorWrite(-min_speed, -min_speed, min_speed, min_speed);
    } else if (error >= -stop_threshold && error <= stop_threshold) {
      motorStop();
      break;
    } else {
      motorWrite(pd_value, pd_value, -pd_value, -pd_value);
    }
    previous_error = error;
  }
  delay(100);
}

void turnDegreeFront(int relative_degree) {
  int min_speed = 30;                // ความเร็วต่ำสุด
  int max_speed = 100;               // ความเร็วสูงสุด
  float kp = 2.0;                    // KP
  float kd = 0.1;                    // KD
  float small_angle_threshold = 10;  // หุ่นยนต์จะใช้ความเร็วต่ำสุดเมื่อเข้าใกล้องศาที่กำหนด
  float stop_threshold = 2.0;        // กำหนดความคลาดเคลื่อนที่ยอมรับได้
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
      motorWrite(min_speed, min_speed, 0, 0);
    } else if (error < -stop_threshold && error > -small_angle_threshold) {
      motorWrite(0, 0, min_speed, min_speed);
    } else if (error >= -stop_threshold && error <= stop_threshold) {
      motorStop();
      break;
    } else {
      if (error <= 0) motorWrite(20, 20, -pd_value, -pd_value);
      else if (error > 0) motorWrite(pd_value, pd_value, 20, 20);
    }
    previous_error = error;
  }
}

void turnDegreeBack(int relative_degree) {
  int min_speed = 30;                // ความเร็วต่ำสุด
  int max_speed = 100;               // ความเร็วสูงสุด
  float kp = 2.0;                    // KP
  float kd = 0.1;                    // KD
  float small_angle_threshold = 10;  // หุ่นยนต์จะใช้ความเร็วต่ำสุดเมื่อเข้าใกล้องศาที่กำหนด
  float stop_threshold = 2.0;        // กำหนดความคลาดเคลื่อนที่ยอมรับได้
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
      motorWrite(0, 0, -min_speed, -min_speed);
    } else if (error < -stop_threshold && error > -small_angle_threshold) {
      motorWrite(-min_speed, -min_speed, 0, 0);
    } else if (error >= -stop_threshold && error <= stop_threshold) {
      motorStop();
      break;
    } else {
      if (error <= 0) motorWrite(pd_value, pd_value, -20, -20);
      else if (error > 0) motorWrite(-20, -20, -pd_value, -pd_value);
    }
    previous_error = error;
  }
}

void LL(float time) {
  float target_degree = current_degree - 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(-100, -100, 100, 100);
  delay(time * power_factor);
  motorStop();
  delay(250);
}

void RR(float time) {
  float target_degree = current_degree + 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(100, 100, -100, -100);
  delay(time * power_factor);
  motorStop();
  delay(250);
}

void TL(float time) {
  float target_degree = current_degree - 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(0, 0, 100, 100);
  delay(time * power_factor);
  motorStop();
}

void TR(float time) {
  float target_degree = current_degree + 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(100, 100, 0, 0);
  delay(time * power_factor);
  motorStop();
}

void TL_B(float time) {
  float target_degree = current_degree + 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(0, 0, -100, -100);
  delay(time * power_factor);
  motorStop();
}

void TR_B(float time) {
  float target_degree = current_degree - 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(-100, -100, 0, 0);
  delay(time * power_factor);
  motorStop();
}

void test_spin() {
  while (1) {
    STOP();
    setAngleOffset();
    current_degree = 0;
    spinDegree(-90);

    STOP();
    setAngleOffset();
    current_degree = 0;
    spinDegree(90);

    STOP();
    setAngleOffset();
    current_degree = 0;
    spinDegree(-180);
  }
}

void setSpeed_spin(int setSpeed) {
  max_speedSpin = setSpeed;
}

void setDegreeStop_SpinLeft(float setDegree) {
  stop_threshold_SpinLeft = setDegree;
}

void setDegreeStop_SpinRight(float setDegree) {
  stop_threshold_SpinRigth = setDegree;
}

void setDegreeStop_Spin180(float setDegree) {
  stop_threshold_Spin180 = setDegree;
}