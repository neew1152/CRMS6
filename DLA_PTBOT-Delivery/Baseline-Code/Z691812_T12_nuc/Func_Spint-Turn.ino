void spinDegree(float relative_degree) {
  motorStop();
  const int min_speed = 25;              // ความเร็วต่ำสุด
  const int max_speed = 70;              // ความเร็วสูงสุด
  const float kp = 3.5;                  // ความไวในการเข้าเป้า
  const float kd = 9.0;                  // ตัวช่วยเบรก
  const float stop_threshold = 0.8;      // ความคลาดเคลื่อนที่ยอมรับได้
  const unsigned long sample_time = 10;  // คาบเวลาคำนวณ

  float target_degree = current_degree + relative_degree;
  while (target_degree > 180) target_degree -= 360;
  while (target_degree < -180) target_degree += 360;
  current_degree = target_degree;

  auto calcError = [&](float angle) -> float {
    float err = target_degree - angle;
    while (err > 180) err -= 360;
    while (err < -180) err += 360;
    if (relative_degree >= 180 && err < -170) err += 360;
    else if (relative_degree <= -180 && err > 170) err -= 360;
    return err;
  };

  float current_angle = angleRead(YAW);
  float previous_error = calcError(current_angle);

  unsigned long start_time = millis();
  unsigned long last_sample_time = start_time;
  unsigned long settle_timer = start_time;

  bool is_settling = false;
  int still_count = 0;
  float stall_boost = 0;

  while (1) {
    unsigned long now = millis();
    if (now - start_time > 2000) break;

    unsigned long dt_ms = now - last_sample_time;
    if (dt_ms < sample_time) continue;
    last_sample_time = now;

    current_angle = angleRead(YAW);
    float error = calcError(current_angle);

    float dt_factor = 10.0f / (float)dt_ms;
    float derivative = (error - previous_error) * dt_factor;
    previous_error = error;

    if (fabs(error) <= stop_threshold) {
      if (fabs(derivative) < 0.25) {
        motorStop();
        still_count = 0;
        stall_boost = 0;
        if (!is_settling) {
          is_settling = true;
          settle_timer = now;
        }
        if (now - settle_timer >= 40) break;
        continue;
      } else {
        is_settling = false;
      }
    } else {
      is_settling = false;
    }
    if (fabs(derivative) < 0.12) {
      still_count++;
    } else {
      still_count = 0;
      stall_boost = 0;
    }
    float pd_value = (error * kp) + (derivative * kd);
    int current_max = max_speed;
    unsigned long elapsed = now - start_time;
    if (elapsed < 40) {
      current_max = map(elapsed, 0, 40, 35, max_speed);
    }

    if (pd_value > current_max) pd_value = current_max;
    else if (pd_value < -current_max) pd_value = -current_max;
    if (fabs(pd_value) < min_speed) {
      if (still_count >= 2) {
        if (still_count > 2) stall_boost += 2.0f;
        if (stall_boost > 20.0f) stall_boost = 20.0f;
        float kick = min_speed + stall_boost;
        if (kick > current_max) kick = current_max;
        pd_value = (error > 0) ? kick : -kick;
      } else if (fabs(derivative) < 0.18 && (error * pd_value > 0)) {
        float creep = min_speed * 0.85f;
        pd_value = (error > 0) ? creep : -creep;
      }
    }

    int motor_pwm = (int)round(pd_value);
    motorWrite(1, motor_pwm);
    motorWrite(2, -motor_pwm);
  }

  motorStop();
}

void spinDegree_slow(int relative_degree) {
  motorStop();
  delay(delayALL);
  const int min_speed = 25;                // ความเร็วต่ำสุด
  const int max_speed = 30;                // ความเร็วสูงสุด
  const float kp = 2.5;                    // KP
  const float kd = 1.2;                    // KD
  const float small_angle_threshold = 15;  // เข้าใกล้ระยะนี้จะลดมาใช้ความเร็วต่ำ
  const float stop_threshold = 2.0;        // ความคลาดเคลื่อนที่ยอมรับได้
  const unsigned long sample_time = 10;    // อ่าน Gyro
  const unsigned long timeout = 4000;      // Timeout

  float target_degree = current_degree + relative_degree;
  while (target_degree > 180) target_degree -= 360;
  while (target_degree < -180) target_degree += 360;
  current_degree = target_degree;

  auto calcError = [&](float angle) -> float {
    float err = target_degree - angle;
    while (err > 180) err -= 360;
    while (err < -180) err += 360;
    if (relative_degree >= 180 && err < -170) err += 360;
    else if (relative_degree <= -180 && err > 170) err -= 360;
    return err;
  };

  float current_angle = angleRead(YAW);
  float previous_error = calcError(current_angle);
  unsigned long start_time = millis();
  unsigned long last_sample_time = start_time;
  unsigned long timer_turn = start_time;
  bool is_settling = false;
  int still_count = 0;
  float stall_boost = 0;

  while (1) {
    unsigned long now = millis();
    if (now - start_time > timeout) break;
    unsigned long dt_ms = now - last_sample_time;
    if (dt_ms < sample_time) continue;
    last_sample_time = now;
    current_angle = angleRead(YAW);
    float error = calcError(current_angle);
    float dt_factor = 10.0f / (float)dt_ms;
    float derivative = (error - previous_error) * dt_factor;
    previous_error = error;

    if (fabs(error) <= stop_threshold) {
      motorStop();
      still_count = 0;
      stall_boost = 0;
      if (!is_settling) {
        is_settling = true;
        timer_turn = now;
      }
      if (now - timer_turn >= 100) break;
      continue;
    } else {
      is_settling = false;
    }
    if (fabs(derivative) < 0.12) {
      still_count++;
    } else {
      still_count = 0;
      stall_boost = 0;
    }
    float target_pwm = 0;
    if (fabs(error) < small_angle_threshold) {
      target_pwm = (error > 0) ? min_speed : -min_speed;
    } else {
      target_pwm = (error * kp) + (derivative * kd);
      if (target_pwm > max_speed) target_pwm = max_speed;
      else if (target_pwm < -max_speed) target_pwm = -max_speed;
      if (fabs(target_pwm) < min_speed) {
        target_pwm = (error > 0) ? min_speed : -min_speed;
      }
    }
    if (still_count >= 3) {
      stall_boost += 1.5f;
      if (stall_boost > 15.0f) stall_boost = 15.0f;
      float boost_pwm = min_speed + stall_boost;
      target_pwm = (error > 0) ? boost_pwm : -boost_pwm;
    }

    int motor_pwm = (int)round(target_pwm);
    motorWrite(1, motor_pwm);
    motorWrite(2, -motor_pwm);
  }

  motorStop();  // รับประกันว่ามอเตอร์หยุดสนิททุกกรณี
}

//-----------------------------------------------------------------------------------------
float wrapAngle180(float a) {
  if (!(a == a)) return 0.0f;
  a = fmodf(a + 180.0f, 360.0f);
  if (a < 0.0f) a += 360.0f;
  return a - 180.0f;
}
float calcTurnError(float target_degree, float current_angle, int relative_degree) {
  float error = wrapAngle180(target_degree - current_angle);
  if (abs(relative_degree) >= 170 && fabs(error) > 160.0f) {
    if (relative_degree > 0 && error < 0.0f) error += 360.0f;
    if (relative_degree < 0 && error > 0.0f) error -= 360.0f;
  }
  return error;
}
void moveStraightGyro(int speed, unsigned long duration_ms, float target_angle) {
  if (duration_ms == 0 || speed == 0) return;

  float kp_straight = 1.5f;
  unsigned long start_time = millis();

  while (millis() - start_time < duration_ms) {
    float error = wrapAngle180(target_angle - angleRead(YAW));
    float raw_corr = error * kp_straight;
    int correction = (int)(raw_corr >= 0.0f ? raw_corr + 0.5f : raw_corr - 0.5f);

    int m1_speed = speed + correction;
    int m2_speed = speed - correction;

    if (speed > 0) {
      if (m1_speed > 100) m1_speed = 100;
      if (m1_speed < 0) m1_speed = 0;
      if (m2_speed > 100) m2_speed = 100;
      if (m2_speed < 0) m2_speed = 0;
    } else {
      if (m1_speed < -100) m1_speed = -100;
      if (m1_speed > 0) m1_speed = 0;
      if (m2_speed < -100) m2_speed = -100;
      if (m2_speed > 0) m2_speed = 0;
    }

    motorWrite(1, m1_speed);
    motorWrite(2, m2_speed);
  }
}

void turnDegreeFront(int relative_degree) {
  int straight_speed = 60;
  unsigned long pre_move_time = 120;
  unsigned long post_move_time = 120;
  int min_speed = 35;
  int max_speed = 70;
  float kp = 2.0f;
  float kd = 4.0f;
  float curve_ratio = 0.25f;
  float align_threshold = 20.0f;
  float stop_threshold = 2.5f;
  unsigned long settle_time = 50;
  unsigned long timeout = 1500;

  float start_degree = current_degree;
  moveStraightGyro(straight_speed, pre_move_time, start_degree);
  float target_degree = wrapAngle180(current_degree + relative_degree);
  current_degree = target_degree;

  if (relative_degree != 0) {
    float initial_error = calcTurnError(target_degree, angleRead(YAW), relative_degree);
    float previous_error = initial_error;
    float d_filtered = 0.0f;
    float pd_output = initial_error * kp;
    unsigned long last_pid_time = millis();
    unsigned long timer_turn = millis();
    unsigned long start_time = millis();
    bool timed_out = false;

    while (1) {
      unsigned long now = millis();
      if (now - start_time > timeout) {
        motorWrite(1, 0);
        motorWrite(2, 0);
        timed_out = true;
        break;
      }

      float current_angle = angleRead(YAW);
      float error = calcTurnError(target_degree, current_angle, relative_degree);

      if (now - last_pid_time >= 10) {
        float dt_scale = (now - last_pid_time) / 10.0f;
        if (dt_scale <= 0.0f) dt_scale = 1.0f;

        float d_err = wrapAngle180(error - previous_error);
        float raw_derivative = d_err / dt_scale;
        d_filtered = 0.4f * d_filtered + 0.6f * raw_derivative;

        pd_output = (error * kp) + (d_filtered * kd);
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
        bool same_dir = (error > 0.0f && pd_output > 0.0f) || (error < 0.0f && pd_output < 0.0f);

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

          bool overshot = (initial_error > 0.0f && error < 0.0f) || (initial_error < 0.0f && error > 0.0f);
          if (overshot) {
            int spin_speed = (int)(min_speed * 0.8f);
            if (error > 0.0f) {
              motorWrite(1, spin_speed);
              motorWrite(2, -spin_speed);
            } else {
              motorWrite(1, -spin_speed);
              motorWrite(2, spin_speed);
            }
          } else {
            if (error > 0.0f) {
              motorWrite(1, outer_speed);
              motorWrite(2, inner_speed);
            } else {
              motorWrite(1, inner_speed);
              motorWrite(2, outer_speed);
            }
          }
        }
      }
    }
    if (timed_out) {
      motorWrite(1, 0);
      motorWrite(2, 0);
      return;
    }
  }
  moveStraightGyro(straight_speed, post_move_time, target_degree);
  motorWrite(1, 0);
  motorWrite(2, 0);
}

void turnDegreeBack(int relative_degree) {
  int straight_speed = 60;
  unsigned long pre_move_time = 120;
  unsigned long post_move_time = 120;
  int min_speed = 45;
  int max_speed = 70;
  float kp = 2.2f;
  float kd = 5.0f;
  float curve_ratio = 0.25f;
  float align_threshold = 20.0f;
  float stop_threshold = 2.5f;
  unsigned long settle_time = 50;
  unsigned long timeout = 1500;

  float start_degree = current_degree;
  moveStraightGyro(-straight_speed, pre_move_time, start_degree);
  float target_degree = wrapAngle180(current_degree + relative_degree);
  current_degree = target_degree;

  if (relative_degree != 0) {
    float initial_error = calcTurnError(target_degree, angleRead(YAW), relative_degree);
    float previous_error = initial_error;
    float d_filtered = 0.0f;
    float pd_output = initial_error * kp;
    unsigned long last_pid_time = millis();
    unsigned long timer_turn = millis();
    unsigned long start_time = millis();
    bool timed_out = false;

    while (1) {
      unsigned long now = millis();
      if (now - start_time > timeout) {
        motorWrite(1, 0);
        motorWrite(2, 0);
        timed_out = true;
        break;
      }

      float current_angle = angleRead(YAW);
      float error = calcTurnError(target_degree, current_angle, relative_degree);

      if (now - last_pid_time >= 10) {
        float dt_scale = (now - last_pid_time) / 10.0f;
        if (dt_scale <= 0.0f) dt_scale = 1.0f;

        float d_err = wrapAngle180(error - previous_error);
        float raw_derivative = d_err / dt_scale;
        d_filtered = 0.4f * d_filtered + 0.6f * raw_derivative;

        pd_output = (error * kp) + (d_filtered * kd);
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
        bool same_dir = (error > 0.0f && pd_output > 0.0f) || (error < 0.0f && pd_output < 0.0f);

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

          bool overshot = (initial_error > 0.0f && error < 0.0f) || (initial_error < 0.0f && error > 0.0f);
          if (overshot) {
            int spin_speed = (int)(min_speed * 0.75f);
            if (error > 0.0f) {
              motorWrite(1, spin_speed);
              motorWrite(2, -spin_speed);
            } else {
              motorWrite(1, -spin_speed);
              motorWrite(2, spin_speed);
            }
          } else {
            if (error > 0.0f) {
              motorWrite(1, -inner_speed);
              motorWrite(2, -outer_speed);
            } else {
              motorWrite(1, -outer_speed);
              motorWrite(2, -inner_speed);
            }
          }
        }
      }
    }

    if (timed_out) {
      motorWrite(1, 0);
      motorWrite(2, 0);
      return;
    }
  }
  moveStraightGyro(-straight_speed, post_move_time, target_degree);
  motorWrite(1, 0);
  motorWrite(2, 0);
}