void DoMenu(char btn) {  // รับชื่อปุ่มมาจาก MenuTESTNEW
  setAngleOffset();
  lcdSetTextSize(1);
  tft.fillScreen(ST77XX_BLACK);
  lift(2);

  beep(300);
  // RA_StartUp();
  setAngleOffset();
  current_degree = 0;

  if (X == 0) {
    if (btn == 'A') {
      calibrateCanColor();
    } else if (btn == 'B') {
      CheckColLoop();
    }
  }

  else if (X == 1) {
    if (btn == 'A') {
      ShowValue_Sensor();
    } else if (btn == 'B') {
      ShowDistanceSensorLCD();
      ShowDistanceSensor();
    }
  }

  else if (X == 2) {
    if (btn == 'A') {
      SetBack(25, 100);
      SetBack(25, 140);
    } else if (btn == 'B') {
      SetFront(25, 150);
      SetFront(25, 260);
    }  //maybe 220
  }

  else if (X == 3) {
    if (btn == 'A') {
      SelectPlace();
    } else if (btn == 'B') {
      Test5();
    }
  }

  else if (X == 4) {
    if (btn == 'A') {
      MenuRun();
    } else if (btn == 'B') {
      TestHOLD();
    }
  }

  else if (X == 5) {
    if (btn == 'A') {
      MoveBlock40(1);
    } else if (btn == 'B') {
      MoveBlock40(2);
    }
  }

  else if (X == 6) {
    if (btn == 'A') {
      SetBack(25, 140, 'L');
    } else if (btn == 'B') {
      SetBack(25, 140, 'R');
    }
  }

  else if (X == 7) {
    if (btn == 'A') {
      SetFront(25, 260, 'L');
    } else if (btn == 'B') {
      SetFront(25, 260, 'R');
    }
  }

  else if (X == 8) {
    if (btn == 'A') {
      spinDegree(-90);
    } else if (btn == 'B') {
      spinDegree(90);
    }
  }

  else if (X == 9) {
    if (btn == 'A') {
      MoveBlock60(1);
    } else if (btn == 'B') {
      BackBlock60(1);
    }
  }

  else if (X == 10) {
    if (btn == 'A') {
      Can1();
    } else if (btn == 'B') {
      FullMap();
    }
  }

  else if (X == 11) {
    if (btn == 'A') {
      Can2();
    } else if (btn == 'B') {
    }
  }

  else if (X == 12) {
    if (btn == 'A') {
    } else if (btn == 'B') {
    }
  }

  motorStop();
  delay(100);
}

void DoMenuRun(char btn) {  // รับชื่อปุ่มมาจาก MenuTESTNEW
  setAngleOffset();
  lcdSetTextSize(1);
  tft.fillScreen(ST77XX_BLACK);
  lift(2);

  beep(300);
  setAngleOffset();
  current_degree = 0;

  if (X == 0) {
    if (btn == 'A') {
      FullMap();
    } else if (btn == 'B') {
      SelectPlace();
    }
  }

  else if (X == 1) {
    if (btn == 'A') {
      Retry1();
    } else if (btn == 'B') {
      Retry2();
    }
  }

  else if (X == 2) {
    if (btn == 'A') {
      lift(13);
      servoWrite(chanal_Stock_Tray_Left, Tray_Out_Left);
      servoArmWrite(chanal_Swing_Left, Stock_Left);
    } else if (btn == 'B') {
      lift(13);
      servoWrite(chanal_Stock_Tray_Right, Tray_Out_Right);
      servoArmWrite(chanal_Swing_Right, Stock_Right);
    }
  }

  else if (X == 3) {
    if (btn == 'A') {
      spinDegree(-90);
    } else if (btn == 'B') {
      spinDegree(90);
    }
  }

  motorStop();
  delay(100);
}