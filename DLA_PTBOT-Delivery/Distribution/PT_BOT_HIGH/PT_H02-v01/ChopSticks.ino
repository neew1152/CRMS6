void ChopSticks() {
  FF(Speed_Chopsticks, Distance_ChopSticks);

  while (true) {
    readLine();
    // สีแดง
    if (color() == 'R') {
      lcdClear();
      tft.fillScreen(ST77XX_RED);
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      BB(speedBack, 50);
      delay(100);
      SentBoxRed();
      C1 = 1;
      check_cube();
      SetFront(15);
      BB(speedBack, 150);
      spinDegree(-180);
      FF(Speed_Chopsticks, Distance_ChopSticksBack);
      Step = 1;
      break;
    }

    // สีเขียว
    if (color() == 'G') {
      lcdClear();
      tft.fillScreen(ST77XX_GREEN);
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      BB(speedBack, 50);
      delay(100);
      SentBoxGreen();
      C2 = 1;
      check_cube();
      SetFront(15);
      BB(speedBack, 150);
      spinDegree(-180);
      FF(Speed_Chopsticks, Distance_ChopSticksBack);
      Step = 1;
      break;
    }

    // สีน้ำเงิน
    if (color() == 'B') {
      lcdClear();
      tft.fillScreen(ST77XX_BLUE);
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      BB(speedBack, 50);
      delay(100);
      SentBoxBlue();
      C3 = 1;
      check_cube();
      SetFront(15);
      BB(speedBack, 150);
      spinDegree(-180);
      FF(Speed_Chopsticks, Distance_ChopSticksBack);
      Step = 1;
      break;
    }

    // สีเหลือง
    if (color() == 'Y' && line_value[0] <= 50 && line_value[1] <= 50 && line_value[2] <= 50 && line_value[3] <= 50) {
      lcdClear();
      tft.fillScreen(ST77XX_YELLOW);
      while (1) {
        readLine();
        BB(speedBack);
        if (line_value[1] >= 10 && line_value[2] >= 10) {
          motorStop();
          break;
        }
      }
      BB(speedBack, 50);
      delay(100);
      SentBoxYellow();
      C4 = 1;
      check_cube();
      SetFront(15);
      BB(speedBack, 150);
      spinDegree(-180);
      FF(Speed_Chopsticks, Distance_ChopSticksBack);
      Step = 1;
      break;
    }

    // สีอื่นๆ
    else {
      motorStop();
      Step = 1;
      break;
    }
  }
}