void sppA(int relative_degree) {
  delay(50);
  int min_speed = 20;  // ความเร็วต่ำสุด
  int max_speed = 50;  // ความเร็วสูงสุด
  // float kp = 2.5;                    // KP
  // float kd = 1.2;                    // KD
  float kp = 2.0;  // KP

  float kd = 1.0;                    // KD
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

void spinDegree_slow(int relative_degree) {
  delay(delayALL);
  int min_speed = 25;                // ความเร็วต่ำสุด
  int max_speed = 30;                // ความเร็วสูงสุด
  float kp = 2.5;                    // KP
  float kd = 1.2;                    // KD
  float small_angle_threshold = 15;  // หุ่นยนต์จะใช้ความเร็วต่ำสุดเมื่อเข้าใกล้องศาที่กำหนด
  float stop_threshold = 2.0;        // กำหนดความคลาดเคลื่อนที่ยอมรับได้ 1.5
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
  const int min_speed = 20;             // ความเร็วต่ำสุดที่ล้อเริ่มหมุนได้จริงบนพื้นสนาม
  const int max_speed = 70;             // ความเร็วสูงสุดที่ 70
  const float kp = 3.5;                 // ความไวในการเข้าเป้า (แนะนำ 3.0 - 5.0)
  const float kd = 7.0;                // ตัวช่วยเบรก (ลดลงจาก 15.0 เพราะแรงเฉื่อยที่ความเร็ว 70 น้อยลง)
  const float stop_threshold = 1.0;     // ความคลาดเคลื่อนที่ยอมรับได้ (องศา)
  const unsigned long sample_time = 10; // คาบเวลาคำนวณ PD (10ms = 100Hz)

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
  MoveBlock60(0.05);
  delay(50);
  int min_speed = 35;              // ความเร็วต่ำสุดที่ล้อยังหมุนไหวตอนเก็บมุม
  int max_speed = 70;              // ความเร็วสูงสุดช่วงเข้าโค้ง
  float kp = 2.0;                  // เพิ่มให้ช่วงต้นพุ่งเต็ม 100 ไวๆ
  float kd = 4.0;                  // ช่วยเบรกก่อนถึงเป้า (ใช้กับคาบเวลา 10ms)
  float curve_ratio = 0.25;        // สัดส่วนล้อใน (0.25 = 25% ของล้อนอก) ปรับความกว้างโค้งตรงนี้
  float align_threshold = 20.0;    // เข้าใกล้เป้าระยะนี้จะตัดล้อในเป็น 0 เพื่อเก็บมุมให้ตรง
  float stop_threshold = 2.5;      // ยอมรับความคลาดเคลื่อน ±2.5 องศา (ของเดิม 8.0)
  unsigned long settle_time = 15;  // เช็กนิ่ง 15ms (ถ้าอยากให้ไหลเข้า MoveBlock60 ต่อเลยปรับเป็น 0)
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
    MoveBlock60(0.05);
  } else {
  }
}

void turnDegreeBack(int relative_degree, int Move) {
  BackBlock60(0.05);
  delay(50);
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
    BackBlock60(0.05);
  } else {
  }
}

void LL(float time) {
  float target_degree = current_degree - 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(1, -100);
  motorWrite(2, 100);
  delay(time * power_factor);
  motorStop();
  delay(50);
}

void RR(float time) {
  float target_degree = current_degree + 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(1, 100);
  motorWrite(2, -100);
  delay(time * power_factor);
  motorStop();
  delay(50);
}

void TL(float time) {
  float target_degree = current_degree - 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(1, 20);
  motorWrite(2, 100);
  delay(time * power_factor);
  motorStop();
}

void TR(float time) {
  float target_degree = current_degree + 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  // motorWrite(100, 100, 20, 20);
  motorWrite(1, 100);
  motorWrite(2, 20);
  delay(time * power_factor);
  motorStop();
}

void TL_B(float time) {
  float target_degree = current_degree + 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(1, 20);
  motorWrite(2, -100);
  delay(time * power_factor);
  motorStop();
}

void TR_B(float time) {
  float target_degree = current_degree - 90;
  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;
  current_degree = target_degree;
  motorWrite(1, -100);
  motorWrite(2, 20);
  delay(time * power_factor);
  motorStop();
}

/////----------------------------------