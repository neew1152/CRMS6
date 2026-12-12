void StockINv2(int tray_IN) {
  if (tray_IN == 'l') {  // เก็บกระป๋องซ้าย
    lift(13);
    while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
    servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
    servoArmWrite(chanal_Swing_Left, Stock_Left);
    delay(800);

    lift(7);
    while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
    delay(300);
    servoArmWrite(chanal_Gripper_Left, Close_Left - 15);

    delay(400);
    lift(9);
    servoArmWrite(chanal_Gripper_Left, 0);
    delay(200);
    servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
    delay(200);

    servoArmWrite(chanal_Swing_Left, Swing_Left);
    servoArmWrite(chanal_Gripper_Left, Close_Left);
    lift(3);

  } else if (tray_IN == 'r') { // เก็บกระป๋องขวา
    lift(13);
    while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
    servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right + 9);
    servoArmWrite(chanal_Swing_Right, Stock_Right - 5);
    delay(800);

    lift(7);
    while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
    delay(300);
    servoArmWrite(chanal_Gripper_Right, Close_Right - 15);

    delay(400);
    lift(9);
    servoArmWrite(chanal_Gripper_Right, 0);
    delay(300);
    servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
    delay(200);

    servoArmWrite(chanal_Swing_Right, Swing_Right);
    servoArmWrite(chanal_Gripper_Right, Close_Right);
    lift(3);
  }

  else if(tray_IN == 'a'){ // เก็บทั้งคู่
     lift(13);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right + 9);
      servoArmWrite(chanal_Swing_Left, Stock_Left);
      servoArmWrite(chanal_Swing_Right, Stock_Right - 5);
      delay(800);

      lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      delay(300);
      servoArmWrite(chanal_Gripper_Right, Close_Right - 15);
      servoArmWrite(chanal_Gripper_Left, Close_Left - 15);

      delay(400);
       lift(9);
      servoArmWrite(chanal_Gripper_Right, 0);
      servoArmWrite(chanal_Gripper_Left, 0);
      delay(300);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      delay(200);

      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
      lift(3);
  }
}

void StockOutv2(int tray_OUT){
  if (tray_OUT == 'l'){
      lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoArmWrite(chanal_Gripper_Left, 0);
      servoArmWrite(chanal_Swing_Left, Stock_Left - 7);
      delay(500);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      delay(200);
      servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
      delay(200);
      lift(15);
      delay(400);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      // can_in_gripper[0] = can_in_stock[0];
      // can_in_stock[0] = 'u';
      delay(500);
      lift(3);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
  }

  else if(tray_OUT == 'r'){
     lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoArmWrite(chanal_Gripper_Right, 0);
      servoArmWrite(chanal_Swing_Right, Stock_Right - 7);
      delay(500);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right + 5);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
      delay(200);
      lift(15);
      delay(400);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      // can_in_gripper[1] = can_in_stock[1];
      // can_in_stock[1] = 'u';
      delay(500);
      lift(3);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
  }
  else if(tray_OUT == 'a'){
      lift(7);
      while (abs((encoder.getCount() / 2) - lift_target) > 30) { delay(10); }
      servoArmWrite(chanal_Gripper_Right, 0);
      servoArmWrite(chanal_Gripper_Left, 0);
      servoArmWrite(chanal_Swing_Right, Stock_Right - 7);
      servoArmWrite(chanal_Swing_Left, Stock_Left - 7);
      delay(500);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right + 10);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      delay(200);
      servoArmWrite(chanal_Gripper_Right, Close_Right + 3);
      servoArmWrite(chanal_Gripper_Left, Close_Left + 3);
      delay(200);
      lift(15);
      delay(400);
      servoArmWrite(chanal_Swing_Right, Swing_Right);
      servoArmWrite(chanal_Swing_Left, Swing_Left);
      servoWrite(chanal_Stock_Tray_Right, Tray_In_Right);
      servoWrite(chanal_Stock_Tray_Left, Tray_In_Left);
      // can_in_gripper[1] = can_in_stock[1];
      // can_in_stock[1] = 'u';
      delay(500);
      lift(3);
      servoArmWrite(chanal_Gripper_Right, Close_Right);
      servoArmWrite(chanal_Gripper_Left, Close_Left);
  }
}

void ResetCan() {
  delay(100);
  lift(1);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  delay(700);
  servoArmWrite(chanal_Gripper_Left, Close_Left - 58);
  servoArmWrite(chanal_Gripper_Right, Close_Right - 78);
  delay(500);
  lift(0);
  delay(150);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(100);
  lift(3);
  delay(100);
}

void ResetCanforpick0() {
  delay(100);
  lift(1);
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
  delay(100);
  servoArmWrite(chanal_Gripper_Left, Close_Left - 58);
  servoArmWrite(chanal_Gripper_Right, Close_Right - 78);
  delay(100);
  lift(0);
  delay(100);
  servoArmWrite(chanal_Gripper_Left, Close_Left);
  servoArmWrite(chanal_Gripper_Right, Close_Right);
  delay(100);
  lift(3);
  delay(100);
}
void swap_Can1FAST(char from_grip, char to_grip) {
  if (from_grip == 'l' && to_grip == 'r') {
    servoArmWrite(chanal_Swing_Left, Swing_Left + 10);
    servoArmWrite(chanal_Gripper_Right, Open_Right);
    servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
    delay(100);
    servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
    delay(100);
    servoCloseRight();
    delay(100);
    servoArmWrite(chanal_Gripper_Left, Open_Left - 5);
    delay(100);
    servoArmWrite(chanal_Swing_Right, Swing_Right);
    delay(100);
  } else if (from_grip == 'r' && to_grip == 'l') {
    servoArmWrite(chanal_Swing_Right, Swing_Right + 10);
    servoArmWrite(chanal_Gripper_Left, Open_Left);
    servoArmWrite(chanal_Swing_Left, swing_switch_can_left);
    delay(100);
    servoArmWrite(chanal_Swing_Right, swing_switch_can_right);
    delay(100);
    servoCloseLeft();
    delay(100);
    servoArmWrite(chanal_Gripper_Right, Open_Right - 5);
    delay(100);
    servoArmWrite(chanal_Swing_Left, Swing_Left);
    delay(100);
  }
  servoArmWrite(chanal_Swing_Left, Swing_Left);
  servoArmWrite(chanal_Swing_Right, Swing_Right);
}