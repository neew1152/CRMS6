void Moveuntil_sensorDistant_Middle(){ /*เดินหน้าปกติจนกว่าเซนเซอร์วัดระยะจะเจอระยะปล่อยจุดกลาง*/
    while (true) {
    if ((ADC(5)) >= 700) {
      ao();
      break;
    } else {
      motor(1,20);motor(2,20);}
  }
  ao();
}

void Moveuntil_sensorDistant(){ /*เดินหน้าปกติจนกว่าเซนเซอร์วัดระยะจะเจอ*/
    while (true) {
    if ((ADC(5)) >= 650) {
      ao();
      break;
    } else {
      motor(1,20);motor(2,20);}
  }
  ao();
}
void FF_SONAR(int speedBase, int distant,int encoder) {
  int Slow = 0;
  int Movedirection = 0;
  float kp_straight = 1.0;
  float ki_straight = 0.2;
  float kd_straight = 1.0;

  for (int i = 0; i < 5; i++) updateContinuousYaw();

  float currentYaw = getContinuousYaw();   // อ่านมุมจริงจาก Gyro
  float snappedYaw = getClosestAngle(currentYaw); // หามุมเป้าหมายใกล้สุด เช่น 0, 90, ...

  int target_encoder = 10000000;
  long initialEncoderCount = get_pulse_Encoder();
  unsigned long startTime = millis();
  float integral_straight = 0, preverror_straight = 0;

  while (ADC(5) <= distant) {
    updateContinuousYaw();  //imu
    float current_Yaw = getContinuousYaw();  //imu
    float error_straight = normalizeAngle(snappedYaw - current_Yaw); //imu

    unsigned long now = millis(); //timer
    float deltaTime = max((now - startTime) / 1000.0, 0.001); //timer
    startTime = now; //timer

        integral_straight += error_straight * deltaTime; //timer+imu
        integral_straight = constrain(integral_straight, -50, 50);  //imu
        float derivative = (error_straight - preverror_straight) / deltaTime; //imu+timer
        float output = kp_straight * error_straight + ki_straight * integral_straight + kd_straight * derivative; //imu

        preverror_straight = error_straight;

        int rightSpeed;
        int leftSpeed;

        if(Slow == 1){
          float kp_encoder = 0.05;  
          long encoderMoved = abs(get_pulse_Encoder() - initialEncoderCount);
          long encoderError = target_encoder - encoderMoved;
          float speedReduction = encoderError * kp_encoder;
          speedReduction = constrain(speedReduction, 10, speedBase);

          rightSpeed = constrain(speedReduction - output, 0, 100);
          leftSpeed = constrain(speedReduction + output, 0, 100);
        }
        else{
          rightSpeed = constrain(speedBase - output, 0, 100);
          leftSpeed = constrain(speedBase + output, 0, 100);

        }

        if (Movedirection == 0) {  // เดินหน้า
            motor(1, leftSpeed);
            motor(2, rightSpeed);
            if(Set_Mode_Gyro == 0){
              motor(3, leftSpeed);
              motor(4, rightSpeed);
            }
            
        } else {  // ถอยหลัง
            motor(1, -rightSpeed);
            motor(2, -leftSpeed);
            if(Set_Mode_Gyro == 0){
              motor(3, -rightSpeed);
              motor(4, -leftSpeed);
            } 
        }
    }
    moveStraightSnapToNearest(0, speedBase, encoder, 1.0, 0.2, 1.0, 0); //2block
    ao(); delay(10);
    ao(); 
}