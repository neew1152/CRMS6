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

void measureRobot() {
  setupServo();
  lift(8);
  delay(700);
  servoArmWrite(chanal_Swing_Left, Stock_Left + 10);
  servoArmWrite(chanal_Swing_Right, Stock_Right + 10);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
}

void setupServo() {
  servo_arm.begin();
  servo_arm.setOscillatorFrequency(27000000);
  servo_arm.setPWMFreq(50);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
  servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
}

void retractArmIN() {
  lift(1);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 2);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 2);
  servoArmWrite(chanal_Swing_Left, Swing_Left_center - 5);
  servoArmWrite(chanal_Swing_Right, Swing_Right_center - 5);
}

void KA() {
  retractArmIN();
  // lift(2);
}

void SetArm() {
  for (int i = Swing_Left + 68; i >= Swing_Left; i--) {
    servoArmWrite(chanal_Swing_Left, i);
    delay(6);
  }
  for (int i = Swing_Right + 68; i >= Swing_Right; i--) {
    servoArmWrite(chanal_Swing_Right, i);
    delay(6);
  }
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
}

void SetWall() {
  lift(2);
  servoArmWrite(chanal_Swing_Left, Swing_Left + 70);
  servoArmWrite(chanal_Swing_Right, Swing_Right + 70);
}

void SetArmK() {
  for (int i = Swing_Left - 20; i <= Swing_Left; i++) {
    servoArmWrite(chanal_Swing_Left, i);
    delay(6);
  }
  for (int i = Swing_Right - 20; i <= Swing_Right; i++) {
    servoArmWrite(chanal_Swing_Right, i);
    delay(6);
  }
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  delay(200);
}

void retractArmIN_Setup() {
  // lift(2);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 2);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 2);
  servoArmWrite(chanal_Swing_Left, Swing_Left_center - 5);
  servoArmWrite(chanal_Swing_Right, Swing_Right_center - 5);
  delay(200);
  lift(1);
}

void retractArmIN_Can() {
  lift(3);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 10);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 10);
  servoArmWrite(chanal_Swing_Left, Swing_Left - 13);
  servoArmWrite(chanal_Swing_Right, Swing_Right - 13);
}

void KC() {
  retractArmIN_Can();
}

void servoOpen() {
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
}

void servoOpenLeft() {
  for (int i = Close_Left; i > Open_Left; i--) {
    servoArmWrite(chanal_Gripper_Left, i);
    delay(5);
  }
}

void servoCloseLeft() {
  servoArmWrite(chanal_Gripper_Left, Close_Left);
}

void servoOpenRight() {
  for (int i = Close_Right; i > Open_Right; i--) {
    servoArmWrite(chanal_Gripper_Right, i);
    delay(5);
  }
}

void servoCloseRight() {
  servoArmWrite(chanal_Gripper_Right, Close_Right);
}

void servoClose(int close_degree) {
  servoArmWrite(chanal_Gripper_Left, Close_Left + close_degree);
  servoArmWrite(chanal_Gripper_Right, Close_Right + close_degree);
}

void extendArm() {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
}

void retractArm() {
  swingGripper('l', Swing_Left + 65);
  swingGripper('r', Swing_Right + 65);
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
      servoCloseLeft();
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
      servoCloseRight();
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

void stockLoop(void *pvParameters) {
  while (1) {
    if (stock_flag == -1) {  // stock in left
      lift(13);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      servoArmWrite(chanal_Swing_Left, Stock_Left);
      delay(800);
      lift(9);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      delay(300);
      servoArmWrite(chanal_Gripper_Left, Close_Left - 15);
      delay(200);
      servoArmWrite(chanal_Gripper_Left, 0);
      delay(200);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      delay(200);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      stock_flag = 0;
    } else if (stock_flag == 1) {  // stock out left
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoArmWrite(chanal_Gripper_Left, 0);
      servoArmWrite(chanal_Swing_Left, Stock_Left);
      delay(500);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      delay(300);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      delay(300);
      lift(5);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      delay(300);
      servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
      delay(200);
      lift(15);
      delay(400);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      can_in_stock[0] = 'u';
      delay(500);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      stock_flag = 0;
    } else if (stock_flag == -2) {  // stock in right
      lift(13);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      servoArmWrite(chanal_Swing_Right, Stock_Right);
      delay(800);
      lift(9);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      delay(300);
      servoArmWrite(chanal_Gripper_Right, Close_Right - 15);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, 0);
      delay(200);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      stock_flag = 0;
    } else if (stock_flag == 2) {  // stock out right
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoArmWrite(chanal_Gripper_Right, 0);
      servoArmWrite(chanal_Swing_Right, Stock_Right);
      delay(500);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      delay(300);
      motorWrite(3, 50);
      delay(150);
      motorStop();
      servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
      delay(400);
      lift(15);
      delay(400);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      can_in_stock[1] = 'u';
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      stock_flag = 0;
    } else if (stock_flag == -3) {  // stock in both
      lift(13);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      servoArmWrite(chanal_Swing_Right, Stock_Right);
      servoArmWrite(chanal_Swing_Left, Stock_Left);
      delay(800);
      lift(9);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      delay(300);
      servoArmWrite(chanal_Gripper_Right, Close_Right - 15);
      servoArmWrite(chanal_Gripper_Left, Close_Left - 15);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, 0);
      servoArmWrite(chanal_Gripper_Left, 0);
      delay(200);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      delay(200);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      stock_flag = 0;
    } else if (stock_flag == 3) {  // stock out both
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoArmWrite(chanal_Gripper_Right, 0);
      servoArmWrite(chanal_Gripper_Left, 0);
      servoArmWrite(chanal_Swing_Right, Stock_Right);
      servoArmWrite(chanal_Swing_Left, Stock_Left);
      delay(500);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
      servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
      delay(300);
      motorWrite(3, 50);
      delay(150);
      motorStop();
      servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
      servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
      delay(400);
      lift(15);
      delay(400);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      can_in_stock[1] = 'u';
      delay(500);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      stock_flag = 0;
    }
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void stockIn(char stock, char state, bool wait) {
  switch_flag = 0;
  if (stock == 'l') {
    stock_flag = -1;
    can_in_stock[0] = state;
  } else if (stock == 'r') {
    stock_flag = -2;
    can_in_stock[1] = state;
  }
  if (wait == true) {
    while (1) {
      if (stock_flag == 0) break;
      delay(200);
    }
  }
}

void stockOut(char stock, bool wait) {
  switch_flag = 0;
  if (stock == 'l') stock_flag = 1;
  else if (stock == 'r') stock_flag = 2;
  if (wait == true) {
    while (1) {
      if (stock_flag == 0) break;
      delay(200);
    }
  }
}

void stockInNew(char stock, bool wait) {
  switch_flag = 0;
  if (stock == 'l') stock_flag = -1;
  else if (stock == 'r') stock_flag = -2;
  else if (stock == 'a') stock_flag = -3;
  if (wait == true) {
    while (1) {
      if (stock_flag == 0) break;
      delay(500);
    }
  }
}

void stockOutNew(char stock, bool wait) {
  switch_flag = 0;
  if (stock == 'l') stock_flag = 1;
  else if (stock == 'r') stock_flag = 2;
  else if (stock == 'a') stock_flag = 3;
  if (wait == true) {
    while (1) {
      if (stock_flag == 0) break;
      delay(10);
    }
  }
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

void moveToCanPick0(float distance) {
  vTaskResume(sonarTaskHandle);
  sonar_enable = 1;
  delay(100);
  unsigned long int timer = millis();
  while (readSonar() > distance + 8 && millis() - timer <= 10000) FF(speed_pick_can);
  timer = millis();
  delay(50);
  while (readSonar() > distance && millis() - timer <= 10000) FF(speed_pick_can_slow);
  motorStop();
  vTaskSuspend(sonarTaskHandle);
  sonar_enable = 0;
}

void moveToCan0() {
  delay(10);
  FF(15, 1000);  //1000
  FF(10, 200);   //220
  motorStop();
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

void moveToCanTime(int time) {
  unsigned long int timer = millis();
  while (millis() - timer < time) FF(15);
  motorStop();
}

void shakeGripper(char gripper) {
  int increment = 1;
  int delayTime = 15;  // 25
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

void dropCan(char gripper) {
  if (gripper == 'l') {
    servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
    shakeGripper('l');
    delay(200);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 14);
  } else if (gripper == 'r') {
    servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
    shakeGripper('r');
    delay(200);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 14);
  } else if (gripper == 'a') {
    servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
    servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
    shakeGripper('a');
    delay(200);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 14);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 14);
  }
}

void dropCan(int drop_height, char gripper) {
  if (gripper == 'l') {
    lift(drop_height - 1);
    delay(100);
    servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
    delay(100);
    lift(drop_height + 1);
    delay(100);
    shakeGripper('l');
    delay(200);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 14);
  } else if (gripper == 'r') {
    lift(drop_height - 2);
    delay(100);
    servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
    delay(100);
    lift(drop_height + 1);
    delay(100);
    shakeGripper('r');
    delay(200);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 14);
  } else if (gripper == 'a') {
    lift(drop_height - 1);
    delay(50);
    servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
    servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
    delay(100);
    lift(drop_height + 1);
    delay(100);
    shakeGripper('a');
    delay(200);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 10);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 10);
  }
}

void setCan() {
  lift(0);
  SetArmK();
  delay(100);  //150
  servoArmWrite(chanal_Gripper_Left, Close_Left - open_setCan);
  servoArmWrite(chanal_Gripper_Right, Close_Right - open_setCan);
  delay(75);
  lift(0);
  servoCloseLeft();
  servoCloseRight();
  delay(100);
  lift(2);
  delay(100);
}

void Arm() {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
}

void setCanA() {
  Arm();
  delay(100);
  lift(0);
  delay(250);  //150
  servoArmWrite(chanal_Gripper_Left, Close_Left - open_setCan - 3);
  servoArmWrite(chanal_Gripper_Right, Close_Right - open_setCan - 3);
  servoOpenLeft();
  servoOpenRight();
  delay(100);
  FF(10, 225);
  servoCloseLeft();
  servoCloseRight();
  delay(100);
  lift(2);
  delay(100);
  BB(10, 225);
}

void placeCan1(int drop_height, int distance, char from_gripper, char drop_point) {
  bool switch_can = 0;
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
  lift(drop_height + 3);
  delay(300);
  if (from_gripper == 'l' && drop_point == 'l') {
    swingGripper('l', Swing_Left_side);
    swingGripper('r', Stock_Right + 5);
  } else if (from_gripper == 'l' && drop_point == 'c') {
    swingGripper('l', Swing_Left_center);
    swingGripper('r', Stock_Right + 5);
  } else if (from_gripper == 'r' && drop_point == 'r') {
    swingGripper('l', Stock_Left + 5);
    swingGripper('r', Swing_Right_side);
  } else if (from_gripper == 'r' && drop_point == 'c') {
    swingGripper('l', Stock_Left + 5);
    swingGripper('r', Swing_Right_center);
  } else {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    switchGripper(from_gripper, drop_point);
    switch_can = 1;
  }
  delay(300);
  moveToCanPlace(place_can_distance);
  FF(10);
  delay(50);  //add new
  motorStop();
  delay(200);
  setAngleOffset();
  current_degree = 0;
  BB(10, distance);

  if (switch_can == 0) dropCan(drop_height, from_gripper);
  else dropCan(drop_height, drop_point);
  delay(200);
  vTaskSuspend(switchGripperTaskHandle);
}

void placeCan2(int drop_height, int distance, char left_gripper, char right_gripper) {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
  lift(drop_height + 3);
  if (left_gripper == 'l' && right_gripper == 'r') {
    swingGripper('l', Swing_Left_side);
    swingGripper('r', Swing_Right_side);
  } else if (left_gripper == 'l' && right_gripper == 'c') {
    swingGripper('l', Swing_Left_side);
    swingGripper('r', Swing_Right_center);
  } else if (left_gripper == 'c' && right_gripper == 'r') {
    swingGripper('l', Swing_Left_center);
    swingGripper('r', Swing_Right_side);
  }
  delay(300);
  moveToCanPlace(place_can_distance);
  FF(10);
  delay(50);  //add new
  motorStop();
  delay(200);
  setAngleOffset();
  current_degree = 0;
  BB(10, distance);
  if (left_gripper == 'l' && right_gripper == 'r') {
    dropCan(drop_height, 'a');
  } else if (left_gripper == 'l' && right_gripper == 'c') {
    dropCan(drop_height, 'r');
    lift(drop_height + 3);
    delay(200);
    BB(10, 165);
    dropCan(drop_height, 'l');
  } else if (left_gripper == 'c' && right_gripper == 'r') {
    dropCan(drop_height, 'l');
    lift(drop_height + 3);
    delay(200);
    BB(10, 165);
    dropCan(drop_height, 'r');
  }
  motorStop();
  delay(200);
  vTaskSuspend(switchGripperTaskHandle);
}

void SetFrontToCan(int drop_height, float distance) {
  if (drop_height > 15) drop_height = 15;
  lift(drop_height);
  while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
  moveToCanPlace(distance);
}

void setPlaceTime(int timeleft_side, int timeleft_center, int timeright_center, int timeright_side) {
  place_left_side = timeleft_side;        // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องซ้าย
  place_left_center = timeleft_center;    // ค่าระยะจอดกรณีมือซ้ายวางกระป๋องกลาง
  place_right_center = timeright_center;  // ค่าระยะจอดกรณีมือขวาวางกระป๋องกลาง
  place_right_side = timeright_side;      // ค่าระยะจอดกรณีมือขวาวางกระป๋องขวา
}

void setPlaceTime_side(int timeplace_side) {
  place_LR = timeplace_side;
}

void check_position_stan(char fr_left, char fr_right, char bk_left, char bk_right) {
  position_stan[0] = fr_left;
  position_stan[1] = fr_right;
  position_stan[2] = bk_left;
  position_stan[3] = bk_right;
}

void modesetCanStock(bool state) {
  mode_setCan_Stock = state;
}

void modeCanPlaceLR(bool state) {
  mode_Can_Place_LR = state;
}

void test_EndMission() {
  EndMission();
}

void test_stock() {
  servoArmWrite(chanal_Gripper_Left, Open_Left);
  servoArmWrite(chanal_Gripper_Right, Open_Right);
  while (1) {
    STOP();
    lift(0);
    servoArmWrite(chanal_Swing_Left, Swing_Left);
    servoArmWrite(chanal_Swing_Right, Swing_Right);
    delay(500);
    servoClose(0);
    delay(500);

    stockIn('l', 'l', true);
    delay(500);
    stockIn('r', 'r', true);
    delay(500);
    stockOut('l', true);
    delay(500);
    stockOut('r', true);
    delay(500);
  }
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void dropCanManualT(int drop_height, char gripper) {
  if (gripper == 'l') {
    lift(drop_height);
    delay(300);
    servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
    delay(150);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 7);
    delay(300);
    lift(drop_height + 1);
    delay(150);
    // servoArmWrite(chanal_Gripper_Left, Open_Left - 7);
  } else if (gripper == 'r') {
    lift(drop_height);
    delay(300);
    servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
    delay(50);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 8);
    delay(300);
    lift(drop_height + 1);
    delay(50);
    // servoArmWrite(chanal_Gripper_Right, Open_Right - 8);
  } else if (gripper == 'a') {
    lift(drop_height);
    delay(300);
    servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
    servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
    delay(150);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 7);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 8);
    delay(300);
    lift(drop_height + 1);
    delay(150);
    // servoArmWrite(chanal_Gripper_Left, Open_Left - 3);
    // servoArmWrite(chanal_Gripper_Right, Open_Right - 8);
  }
}

void PickManual(int pick_height) {
  if (pick_height != 0) PickManualT(pick_height, pick_can_distance);
  else PickManualT(pick_height, pick_can_floor);
}

void PickManualT(int pick_height, float distance) {
  servoArmWrite(chanal_Swing_Left, Swing_Left - 2);
  servoArmWrite(chanal_Swing_Right, Swing_Right - 2);
  servoArmWrite(chanal_Gripper_Left, Open_Left - 15);
  servoArmWrite(chanal_Gripper_Right, Open_Right - 15);
  lift(pick_height);
  if (distance != pick_can_floor) {
    moveToCanPick(distance);
  } else {
    moveToCan0();
  }

  // STOP();

  servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
  lift(pick_height - 1);
  motorWrite(3, 20);
  delay(150);
  motorStop();
  delay(200);
  servoCloseLeft();
  servoCloseRight();
  delay(150);
  lift(pick_height + 3);
  delay(200);
  BB(30, after_pick_can_distance);
  lift(2);
   if (pick_height == 0) {
    ResetCanforpick0();  // เปลี่ยนเป็นชื่อฟังก์ชันรีเซ็ตกระป๋อง/ตัวแปรที่ใช้งานจริงในโปรเจกต์ 
  }
}

// void PickManualT(int pick_height, float distance) {
//   servoArmWrite(chanal_Swing_Left, Swing_Left - 2);
//   servoArmWrite(chanal_Swing_Right, Swing_Right - 2);
//   servoArmWrite(chanal_Gripper_Left, Open_Left - 15);
//   servoArmWrite(chanal_Gripper_Right, Open_Right - 15);
//   lift(pick_height);
//   if (distance != pick_can_floor) {
//     moveToCanPick(distance);
//   } else {
//     moveToCan0();
//   }
//   servoArmWrite(chanal_Gripper_Left, Close_Left - Open_Drop_Left);
//   servoArmWrite(chanal_Gripper_Right, Close_Right - Open_Drop_Right);
//   lift(pick_height - 1);
//   motorWrite(3, 20);
//   delay(150);
//   motorStop();
//   delay(200);
//   servoCloseLeft();
//   servoCloseRight();
//   delay(150);
//   lift(pick_height + 3);
//   delay(200);
//   BB(30, after_pick_can_distance);
//   lift(2);
// }

// void placeCan1Manual(int drop_height, char from_gripper, char drop_point) {
//   bool switch_can = 0;
//   servoArmWrite(chanal_Swing_Left, Swing_Left);
//   servoArmWrite(chanal_Swing_Right, Swing_Right);
//   servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
//   servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
//   lift(drop_height + 3);
//   delay(200);
//   if (from_gripper == 'l' && drop_point == 'l') {
//     swingGripper('l', Swing_Left_side + 5);
//     swingGripper('r', Stock_Right);
//   } else if (from_gripper == 'l' && drop_point == 'c') {
//     swingGripper('l', Swing_Left_center - 5);
//     swingGripper('r', Stock_Right + 5);
//   } else if (from_gripper == 'r' && drop_point == 'r') {
//     swingGripper('l', Stock_Left );
//     swingGripper('r', Swing_Right_side + 5);
//   } else if (from_gripper == 'r' && drop_point == 'c') {
//     swingGripper('l', Stock_Left);
//     swingGripper('r', Swing_Right_center - 5);
//   } else if (from_gripper == 'l' && drop_point == 's') {
//     swingGripper('l', Swing_Left);
//     swingGripper('r', Stock_Right + 5);
//   } else if (from_gripper == 'r' && drop_point == 's') {
//     swingGripper('l', Stock_Left + 5);
//     swingGripper('r', Swing_Right);
//   } else {
//     vTaskResume(switchGripperTaskHandle);
//     delay(10);
//     switchGripper(from_gripper, drop_point);
//     switch_can = 1;
//   }
//   delay(150);
//   if (drop_point == 'c') {
//     moveToCanPlace(place_can_distance + 1);
//   } else {
//     moveToCanPlace(place_can_distance + 3.5);
//   }
//   FF(10);
//   delay(50);  //add new
//   motorStop();
//   delay(150);
//   setAngleOffset();
//   current_degree = 0;
//   lift(drop_height + 0);
//   if (switch_can == 0) dropCanManualT(drop_height, from_gripper);
//   else dropCanManualT(drop_height, drop_point);
//   motorStop();
//   delay(100);
//   BB(30, after_place_can_distance);
//   lift(2);
//   servoArmWrite(chanal_Swing_Left, Swing_Left);
//   servoArmWrite(chanal_Swing_Right, Swing_Right);
//   servoCloseLeft();
//   servoCloseRight();
//   delay(200);
//   vTaskSuspend(switchGripperTaskHandle);
//   if (drop_height == 15) {
//     delay(500);
//   }
// }

void placeCan2Manual(int drop_height, char left_gripper, char right_gripper) {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
   if (drop_height >= 14) {
    ResetCan();
    delay(100);
  }
  lift(drop_height + 3);
  delay(200);
  if (left_gripper == 'l' && right_gripper == 'r') {
    swingGripper('l', Swing_Left_side);
    swingGripper('r', Swing_Right_side);
  } else if (left_gripper == 'l' && right_gripper == 'c') {
    swingGripper('l', Swing_Left_side);
    swingGripper('r', Swing_Right_center);
  } else if (left_gripper == 'c' && right_gripper == 'r') {
    swingGripper('l', Swing_Left_center);
    swingGripper('r', Swing_Right_side);
  } else if (left_gripper == 's' && right_gripper == 's') {
    swingGripper('l', Swing_Left);
    swingGripper('r', Swing_Right);
  }
  delay(150);
  if (left_gripper == 'c' || right_gripper == 'c') {
    moveToCanPlace(place_can_distance + 2.5);
  } else {
    moveToCanPlace(place_can_distance + 3.5);
  }
  FF(10);
  delay(50);  //add new
  motorStop();
  delay(200);
  setAngleOffset();
  current_degree = 0;
  lift(drop_height + 0);
  if (left_gripper == 'l' && right_gripper == 'r') {
    dropCanManualT(drop_height, 'a');
  } else if (left_gripper == 'l' && right_gripper == 'c') {
    dropCanManualT(drop_height, 'r');
    dropCanManualT(drop_height, 'l');
  } else if (left_gripper == 'c' && right_gripper == 'r') {
    dropCanManualT(drop_height, 'l');
    dropCanManualT(drop_height, 'r');
  }
  motorStop();
  delay(100);
  BB(30, after_place_can_distance);
  lift(2);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoCloseLeft();
  servoCloseRight();
  delay(200);
  vTaskSuspend(switchGripperTaskHandle);
  if (drop_height == 15) {
    delay(500);
  }
}

void StockIN(char replaceValue) {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  if (replaceValue == 'l' && can_in_stock[0] == 'u') {
    stockInNew('l', false);
    delay(350);

    can_in_stock[0] = 'l';
  }
  if (replaceValue == 'r' && can_in_stock[0] == 'u') {
    stockInNew('r', false);
    delay(350);

    can_in_stock[1] = 'r';
  }
  if (replaceValue == 'a' && can_in_stock[0] == 'u' && can_in_stock[1] == 'u') {
    stockInNew('a', false);
    delay(350);
    can_in_stock[0] = 'l';
    can_in_stock[1] = 'r';
  }
  delay(2250);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  lift(1);
  delay(150);
}

void StockOut(int replaceValue) {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  if (replaceValue == 'l' && can_in_stock[0] != 'u') {
    stockOutNew('l', false);
    delay(350);

    can_in_stock[0] = 'u';
  }
  if (replaceValue == 'r' && can_in_stock[1] != 'u') {
    stockOutNew('r', false);
    delay(350);

    can_in_stock[1] = 'u';
  }
  if (replaceValue == 'a' && can_in_stock[0] != 'u' && can_in_stock[1] != 'u') {
    stockOutNew('a', false);
    delay(350);

    can_in_stock[1] = 'u';
  }
  delay(2000);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  lift(1);
  delay(150);
}
void Swap_can(int L, int R) {
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(300);
  if (L == 'l' && R == 'r' || L == 'L' && R == 'R') {
    servoArmWrite(chanal_Swing_Left, Swing_Left + 10);
    servoArmWrite(chanal_Gripper_Right, Open_Right);
    servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
    delay(200);
    servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
    delay(200);
    servoCloseRight();
    delay(200);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 15);
    delay(200);
    servoArmWrite(chanal_Swing_Right, Swing_Right);
    delay(200);
  } else if (L == 'r' && R == 'l' || L == 'R' && R == 'L') {
    servoArmWrite(chanal_Swing_Right, Swing_Right + 10);
    servoArmWrite(chanal_Gripper_Left, Open_Left);
    servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
    delay(200);
    servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
    delay(200);
    servoCloseLeft();
    delay(200);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 15);
    delay(200);
    servoArmWrite(chanal_Swing_Left, Swing_Left);
    delay(200);
  } else {
  }
  delay(200);
}



void swap_Can1(char from_grip, char to_grip) {
  if (from_grip == 'l' && to_grip == 'r') {
    servoArmWrite(chanal_Swing_Left, Swing_Left + 10);
    servoArmWrite(chanal_Gripper_Right, Open_Right);
    servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
    delay(200);
    servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
    delay(200);
    servoCloseRight();
    delay(200);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 5);
    delay(200);
    servoArmWrite(chanal_Swing_Right, Swing_Right);
    delay(200);
  } else if (from_grip == 'r' && to_grip == 'l') {
    servoArmWrite(chanal_Swing_Right, Swing_Right + 10);
    servoArmWrite(chanal_Gripper_Left, Open_Left);
    servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
    delay(200);
    servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
    delay(200);
    servoCloseLeft();
    delay(200);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 5);
    delay(200);
    servoArmWrite(chanal_Swing_Left, Swing_Left);
    delay(200);
  }
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
}

void swap_Can2() {
}
void placeCan1Manual(int drop_height, char from_gripper, char drop_point) {
  bool switch_can = 0;
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
  servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
   if (drop_height >= 14) {
    ResetCan();
    delay(100);
  }
  lift(drop_height + 3);
  delay(200);
  if (from_gripper == 'l' && drop_point == 'l') {
    swingGripper('l', Swing_Left_side + 5);
    swingGripper('r', Stock_Right - 10);
  } else if (from_gripper == 'l' && drop_point == 'c') {
    swingGripper('l', Swing_Left_center);
    swingGripper('r', Stock_Right - 2);
  } else if (from_gripper == 'r' && drop_point == 'r') {
    swingGripper('l', Stock_Left);
    swingGripper('r', Swing_Right_side + 5);
  } else if (from_gripper == 'r' && drop_point == 'c') {
    swingGripper('l', Stock_Left);
    swingGripper('r', Swing_Right_center - 2);
  } else if (from_gripper == 'l' && drop_point == 's') {
    swingGripper('l', Swing_Left);
    swingGripper('r', Stock_Right + 5);
  } else if (from_gripper == 'r' && drop_point == 's') {
    swingGripper('l', Stock_Left + 5);
    swingGripper('r', Swing_Right);
  } else {
    vTaskResume(switchGripperTaskHandle);
    delay(10);
    switchGripper(from_gripper, drop_point);
    switch_can = 1;
  }
  delay(150);
  if (drop_point == 'c') {
    moveToCanPlace(place_can_distance + 1);
  } else {
    moveToCanPlace(place_can_distance + 3.5);
  }
  FF(10);
  delay(50);  //add new
  motorStop();
  delay(150);
  setAngleOffset();
  current_degree = 0;
  lift(drop_height + 0);
  if (switch_can == 0) dropCanManualT(drop_height, from_gripper);
  else dropCanManualT(drop_height, drop_point);
  if (from_gripper == 'l' && drop_point == 'c') {
    servoArmWrite(chanal_Gripper_Left, Open_Left - 30);
  } else if (from_gripper == 'r' && drop_point == 'c') {
    servoArmWrite(chanal_Gripper_Right, Open_Right - 30);
  }

  motorStop();
  delay(100);
  BB(30, after_place_can_distance);
  lift(2);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  servoCloseLeft();
  servoCloseRight();
  delay(200);
  vTaskSuspend(switchGripperTaskHandle);
  if (drop_height == 15) {
    delay(500);
  }
}