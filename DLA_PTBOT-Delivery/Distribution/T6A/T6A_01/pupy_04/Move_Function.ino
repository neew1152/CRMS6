void dow_F() {
  ao();
  servoRun(1, 125);
  delay(1000);
  servoRun(1, 60);
}

void Move_untilline_SetUpbody(int delay_Back) {
  status_check = 0;
  while (((ADC(0)) >= S0) || ((ADC(1)) >= S1)) {
    motor(1, 20);
    motor(2, 20);
    motor(3, 20);
    motor(4, 20);
    if ((ADC(0)) <= S0) {
      status_check = 1;
      break;
    } else if ((ADC(1)) <= S1) {
      status_check = 2;
      break;
    }
  }
  if ((status_check == 1) || ((ADC(0)) <= S0)) {
    while ((ADC(1)) >= S1) {
      motor(1, 0);
      motor(2, 40);
      motor(3, 0);
      motor(4, 40);
    }
  } else if ((status_check == 2) || ((ADC(1)) <= S1)) {
    while ((ADC(0)) >= S0) {
      motor(1, 40);
      motor(2, 0);
      motor(3, 40);
      motor(4, 0);
    }
  }
  ao();
  delay(500);
  moveStraightSnapToNearest(1, 20, delay_Back, 1, 0.5, 0);
  ao();
}

void MoveBack_untilline_SetUpbody(int delay_move) {
  status_check = 0;
  while (((ADC(2)) >= S2) || ((ADC(3)) >= S3)) {
    motor(1, -20);
    motor(2, -20);
    motor(3, -20);
    motor(4, -20);
    if ((ADC(2)) <= S2) {
      status_check = 1;
      break;
    } else if ((ADC(3)) <= S3) {
      status_check = 2;
      break;
    }
  }
  if ((status_check == 1) || ((ADC(2)) <= S2)) {
    while ((ADC(3)) >= S3) {
      motor(1, -0);
      motor(2, -40);
      motor(3, -0);
      motor(4, -40);
    }
  } else if ((status_check == 2) || ((ADC(3)) <= S3)) {
    while ((ADC(2)) >= S2) {
      motor(1, -40);
      motor(2, -0);
      motor(3, -40);
      motor(4, -0);
    }
  }
  ao();
  delay(500);
  moveStraightSnapToNearest(0, 20, delay_move, 1, 0.5, 0);
  ao();
}