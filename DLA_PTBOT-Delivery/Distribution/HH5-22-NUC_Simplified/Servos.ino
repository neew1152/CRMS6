void servoArmWrite(byte channel, byte degree) {
  if (channel <= 4) {
    byte servo_pin[] = { 12, 13, 14, 15 };
    if (degree < 0)
      degree = 0;
    else if (degree > 180)
      degree = 180;
    servo_arm.setPWM(servo_pin[channel], 0, map(degree, 0, 180, 111, 492));
  }
}

void BalanceArm(char position) {
  switch (position) {
    case 'A':
      servoArmWrite(chanal_Gripper_Left, Close_Left + 15);
      servoArmWrite(chanal_Gripper_Right, Close_Right + 15);
      servoArmWrite(chanal_Swing_Left, Swing_Left - 30);
      servoArmWrite(chanal_Swing_Right, Swing_Right - 30);
      break;

    case 'C':
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoArmWrite(chanal_Swing_Left, Swing_Left - 15);
      servoArmWrite(chanal_Swing_Right, Swing_Right - 15);
      break;

    case 'O':
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoArmWrite(chanal_Gripper_Left, Open_Left);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      break;

    case 'S':
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      break;

    case 'W':
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoArmWrite(chanal_Swing_Left, Swing_Left + 75);
      servoArmWrite(chanal_Swing_Right, Swing_Right + 75);
      break;
  }
  delay(200);
}

void Pick_StockAll() {
  lift(14);
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
  delay(750);
  servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
  delay(500);
  lift(7);
  delay(500);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(500);
  lift(13);
  delay(750);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  lift(3);
}

void Put_StockAll() {
  lift(14);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
  delay(750);
  servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
  delay(500);
  lift(7);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Open_Stock_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Stock_Right);
  delay(500);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
  delay(500);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  delay(500);
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  lift(3);
}

void Pick_StockLeft() {
  lift(14);
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
  delay(750);
  servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
  delay(500);
  lift(6);
  delay(500);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  delay(500);
  lift(13);
  delay(750);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  lift(3);
}

void Put_StockLeft() {
  lift(14);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
  delay(750);
  servoArmWrite(chanal_Swing_Left, Swing_Stock_Left);
  delay(500);
  lift(6);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
  delay(750);
  servoArmWrite(chanal_Gripper_Left, Open_Stock_Left);
  delay(500);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  delay(500);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  delay(500);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  lift(3);
}

void Pick_StockRight() {
  lift(14);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
  delay(750);
  servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
  delay(500);
  lift(7);
  delay(500);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(500);
  lift(13);
  delay(750);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  lift(3);
}

void Put_StockRight() {
  lift(14);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
  delay(750);
  servoArmWrite(chanal_Swing_Right, Swing_Stock_Right);
  delay(500);
  lift(7);
  delay(750);
  servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
  delay(750);
  servoArmWrite(chanal_Gripper_Right, Open_Stock_Right);
  delay(500);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
  delay(500);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  delay(500);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  lift(3);
}

void switchGripperLoop(void *pvParameters) {
  while (1) {
    if (switch_flag == -1) {  //ซ้ายวางแท่น จากซ้ายไปขวา
      servoArmWrite(chanal_Swing_Right, Swing_Right + 10);
      servoArmWrite(chanal_Gripper_Left, Open_Left + 8);
      servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
      delay(200);
      servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
      delay(200);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Open_Right - 15);
      delay(200);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      delay(200);
      switch_flag = 0;
    } else if (switch_flag == 1) {  //ขวาวางแท่น จากขวาไปซ้าย
      servoArmWrite(chanal_Swing_Left, Swing_Left + 10);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
      delay(200);
      servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      delay(200);
      servoArmWrite(chanal_Gripper_Left, Open_Left - 15);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      delay(200);
      switch_flag = 0;
    }
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

void switchGripper(char from_gripper, char to_gripper) {
  if (from_gripper == 'l' && to_gripper == 'r') switch_flag = 1;
  else if (from_gripper == 'r' && to_gripper == 'l') switch_flag = -1;
}

void swingGripper(char gripper, int degree) {
  if (gripper == 'l') {
    swing_current_degree[0] = degree;
    servoArmWrite(chanal_Swing_Left, swing_current_degree[0]);
  } else if (gripper == 'r') {
    swing_current_degree[1] = degree;
    servoArmWrite(chanal_Swing_Right, swing_current_degree[1]);
  }
}

void liftLoop(void *pvParameters) {
  const int CLK = 39;
  const int DT = 36;
  float error, previous_error = 0, integral = 0, derivative;
  float p_value, i_value, d_value, motor_speed;
  float Kp = 3.0, Ki = 0.001, Kd = 0.05;

  encoder.attachHalfQuad(DT, CLK);
  encoder.setCount(0);

  long last_encoder_count = 0;
  unsigned long last_change_time = millis();
  const unsigned long timeout_ms = 500;

  int last_lift_target = lift_target;
  bool stopped_due_to_timeout = false;

  while (1) {
    long current_count = encoder.getCount() / 2;
    error = current_count - lift_target;

    // ตรวจจับการเปลี่ยนแปลงของ encoder
    if (abs(abs(current_count) - abs(last_encoder_count)) > 5) {
      last_change_time = millis();
      last_encoder_count = current_count;
    }

    // ตรวจสอบว่ามีการเปลี่ยนแปลง lift_target หรือไม่
    if (lift_target != last_lift_target) {
      // หากเคยหยุดจาก timeout ให้เริ่มใหม่
      stopped_due_to_timeout = false;
      last_change_time = millis();
      integral = 0;
      previous_error = 0;
      last_lift_target = lift_target;
    }

    // หยุดหาก encoder ไม่ขยับเป็นระยะเวลาหนึ่ง
    if (!stopped_due_to_timeout && millis() - last_change_time > timeout_ms) {
      motorWrite(3, 0);
      stopped_due_to_timeout = true;
    }

    // หากอยู่ในสถานะหยุดจาก timeout ให้รอจน lift_target เปี่ยนก่อนจะกลับมาทำงาน
    if (stopped_due_to_timeout) {
      vTaskDelay(10 / portTICK_PERIOD_MS);
      continue;
    }

    // PID control
    p_value = Kp * error;
    integral += error;
    i_value = Ki * integral;
    derivative = error - previous_error;
    d_value = Kd * derivative;
    motor_speed = p_value + i_value + d_value;

    motor_speed = constrain(motor_speed, -100, 100);

    if (abs(error) >= 5)
      motorWrite(3, motor_speed);
    else
      motorWrite(3, 0);

    previous_error = error;
    vTaskDelay(50 / portTICK_PERIOD_MS);
  }
}

void lift(int position) {
  if (position > 17) position = 17;
  lift_target = position * lift_Sensitivity;
  if (lift_target > 900) lift_target = 900;
}

void moveToCanPick(float distance) {
  vTaskResume(sonarTaskHandle);
  sonar_enable = 1;
  delay(200);
  unsigned long int timer = millis();
  while (readSonar() > distance + 8 && millis() - timer <= 10000) FF(speed_pick_can);
  timer = millis();
  delay(100);
  while (readSonar() > distance && millis() - timer <= 10000) FF(speed_pick_can_slow);
  FF(10);
  delay(20);
  motorStop();
  vTaskSuspend(sonarTaskHandle);
  sonar_enable = 0;
}

void moveToCanPlace(float distance) {
  vTaskResume(sonarTaskHandle);
  sonar_enable = 1;
  delay(200);
  unsigned long int timer = millis();
  while (readSonar() > distance + 8 && millis() - timer <= 10000) FF(speed_place_can);
  timer = millis();
  delay(100);
  while (readSonar() > distance && millis() - timer <= 10000) FF(speed_place_can_slow);
  motorStop();
  vTaskSuspend(sonarTaskHandle);
  sonar_enable = 0;
}

void moveToCan(float distance) {
  vTaskResume(sonarTaskHandle);
  sonar_enable = 1;
  delay(200);
  unsigned long int timer = millis();
  while (readSonar() > distance || millis() - timer <= 500) FF(15);
  FF(10, 250);
  motorStop();
  vTaskSuspend(sonarTaskHandle);
  sonar_enable = 0;
}

void shakeGripper(char gripper) {
  int increment = 1;
  int delayTime = 15;
  int swingRange = 11;
  int count_swing = 0;
  if (gripper == 'a') count_swing = 2;
  else count_swing = 3;
  for (int i = 0; i < count_swing; i++) {
    if (gripper == 'l' || gripper == 'a') {
      for (int i = 0; i <= swingRange; i += increment) {
        servoArmWrite(chanal_Swing_Left, swing_current_degree[0] - i);
        if (gripper == 'a') servoArmWrite(chanal_Swing_Right, swing_current_degree[1] - i);
        delay(delayTime);
      }
      for (int i = 0; i <= swingRange * 2; i += increment) {
        servoArmWrite(chanal_Swing_Left, swing_current_degree[0] - swingRange + i);
        if (gripper == 'a') servoArmWrite(chanal_Swing_Right, swing_current_degree[1] - swingRange + i);
        delay(delayTime);
      }
      for (int i = 0; i <= swingRange; i += increment) {
        servoArmWrite(chanal_Swing_Left, swing_current_degree[0] + swingRange - i);
        if (gripper == 'a') servoArmWrite(chanal_Swing_Right, swing_current_degree[1] + swingRange - i);
        delay(delayTime);
      }
    }
    if (gripper == 'r' || gripper == 'a') {
      for (int i = 0; i <= swingRange; i += increment) {
        servoArmWrite(chanal_Swing_Right, swing_current_degree[1] - i);
        if (gripper == 'a') servoArmWrite(chanal_Swing_Left, swing_current_degree[0] - i);
        delay(delayTime);
      }
      for (int i = 0; i <= swingRange * 2; i += increment) {
        servoArmWrite(chanal_Swing_Right, swing_current_degree[1] - swingRange + i);
        if (gripper == 'a') servoArmWrite(chanal_Swing_Left, swing_current_degree[0] - swingRange + i);
        delay(delayTime);
      }
      for (int i = 0; i <= swingRange; i += increment) {
        servoArmWrite(chanal_Swing_Right, swing_current_degree[1] + swingRange - i);
        if (gripper == 'a') servoArmWrite(chanal_Swing_Left, swing_current_degree[0] + swingRange - i);
        delay(delayTime);
      }
    }
  }
}

void PickManual(int pick_height) {
  if (pick_height != 0) PickManual(pick_height, pick_can_distance);
  else PickManual(pick_height, pick_can_floor);
}

void PickManual(int pick_height, float distance) {
  BalanceArm('O');
  lift(pick_height);
  if (distance != pick_can_floor) {
    moveToCanPick(distance);
  } else {
    motorTimeDegree(15, 875);
    motorTimeDegree(7, 1250);
  }
  lift(pick_height - 1);
  delay(250);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(250);
  lift(pick_height + 3);
  delay(500);
  BB(25, after_pick_can_distance);
  lift(3);
}

void dropManual(int drop_height, char gripper) {
  switch (gripper) {
    case 'l':
      lift(drop_height - 1);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Open_Left);
      break;
    case 'r':
      lift(drop_height - 1);
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      break;
    case 'a':
      lift(drop_height - 1);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Open_Left);
      servoArmWrite(chanal_Gripper_Right, Open_Right);
      break;
  }
}

void place1Manual(int drop_height, char from_gripper, char drop_point) {
  bool switch_can = 0;
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  lift(drop_height + 2);
  delay(500);
  switch (from_gripper) {
    case 'l':
      servoArmWrite(chanal_Swing_Right, Swing_Right_Out);
      swingGripper('l', drop_point == 'c' ? Swing_Left_center : Swing_Left_side);
      break;
    case 'r':
      servoArmWrite(chanal_Swing_Left, Swing_Left_Out);
      swingGripper('r', drop_point == 'c' ? Swing_Right_center : Swing_Right_side);
      break;
    default:
      vTaskResume(switchGripperTaskHandle);
      delay(10);
      switchGripper(from_gripper, drop_point);
      switch_can = 1;
      break;
  }
  switch (drop_point) {
    case 'c':
      moveToCanPlace(place_can_distance + 1);
      break;
    default:
      moveToCanPlace(place_can_distance + 2);
      break;
  }
  motorStop();
  setAngleOffset();
  current_degree = 0;
  if (switch_can == 0) dropManual(drop_height, from_gripper);
  else dropManual(drop_height, drop_point);
  BB(25, after_place_can_distance);
  lift(3);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  vTaskSuspend(switchGripperTaskHandle);
}

void place2Manual(int drop_height, char left_gripper, char right_gripper) {
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  lift(drop_height + 2);
  delay(500);
  switch (left_gripper) {
    case 'l':
      swingGripper('l', Swing_Left_side);
      swingGripper('r', right_gripper == 'c' ? Swing_Right_center : Swing_Right_side);
      break;
    case 'c':
      swingGripper('l', Swing_Left_center);
      swingGripper('r', Swing_Right_side);
      break;
  }
  switch (left_gripper) {
    case 'c':
      moveToCanPlace(place_can_distance + 2.5);
      break;
    default:
      moveToCanPlace(place_can_distance + (right_gripper == 'c' ? 2.5 : 3.5));
      break;
  }
  motorStop();
  setAngleOffset();
  current_degree = 0;
  switch (left_gripper) {
    case 'l':
      if (right_gripper == 'r') {
        dropManual(drop_height, 'a');
      } else {
        dropManual(drop_height, 'r');
        dropManual(drop_height, 'l');
      }
      break;
    case 'c':
      dropManual(drop_height, 'l');
      dropManual(drop_height, 'r');
      break;
  }
  BB(25, after_place_can_distance);
  lift(3);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  vTaskSuspend(switchGripperTaskHandle);
}