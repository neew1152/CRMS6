void config() {
  lcdSetTextSize(2);
  lcdPrintText(27, 10, "Servo.ino", 0xf800);

  lcdSetTextSize(1);
  lcdPrintText(17, 40, "Lock0:", 0xffff);
  lcdPrintText(17, 60, "Drop1:", 0xffff);
  lcdPrintText(17, 80, "Drop2:", 0xffff);

  lcdPrintText(75, 35, "|", 0xffff);
  lcdPrintText(75, 40, "|", 0xffff);
  lcdPrintText(75, 45, "|", 0xffff);
  lcdPrintText(75, 50, "|", 0xffff);
  lcdPrintText(75, 55, "|", 0xffff);
  lcdPrintText(75, 60, "|", 0xffff);
  lcdPrintText(75, 65, "|", 0xffff);
  lcdPrintText(75, 70, "|", 0xffff);
  lcdPrintText(75, 75, "|", 0xffff);
  lcdPrintText(75, 80, "|", 0xffff);
  lcdPrintText(75, 85, "|", 0xffff);
  lcdPrintText(75, 90, "|", 0xffff);

  lcdPrintText(85, 40, "Lock1:", 0xffff);
  lcdPrintText(85, 60, "Drop3:", 0xffff);
  lcdPrintText(85, 80, "Drop4:", 0xffff);

  lcdPrintText(55, 40, String(ServoLock0), 0xffff);
  lcdPrintText(55, 60, String(ServoDrop1), 0xffff);
  lcdPrintText(55, 80, String(ServoDrop2), 0xffff);

  lcdPrintText(122, 40, String(ServoLock1), 0xffff);
  lcdPrintText(122, 60, String(ServoDrop3), 0xffff);
  lcdPrintText(122, 80, String(ServoDrop4), 0xffff);

  lcdPrintText(2, 108, "       < GO CHECK >         ", 0xf800);
  lcdPrintText(2, 118, "< LEFT(A)       (B)RIGHT >", 0xf800);
}

void begin_servo() {
  servoWrite(0, ServoLock0);
  servoWrite(1, ServoLock1);
  servoWrite(2, ServoLock_Flag);
}

void settingCube_RedBlue() {
  servoWrite(0, ServoDrop1);
  servoWrite(1, ServoDrop3);
}

void settingCube_GreenYellow() {
  servoWrite(0, ServoDrop2);
  servoWrite(1, ServoDrop4);
}

void SentBoxRed() {
  servoWrite(0, ServoDrop1);
  delay(350);
  servoWrite(0, ServoLock0);
}

void SentBoxGreen() {
  servoWrite(0, ServoDrop2);
  delay(350);
  servoWrite(0, ServoLock0);
}

void SentBoxBlue() {
  servoWrite(1, ServoDrop3);
  delay(350);
  servoWrite(1, ServoLock1);
}

void SentBoxYellow() {
  servoWrite(1, ServoDrop4);
  delay(350);
  servoWrite(1, ServoLock1);
}

void ServoFlag() {
  while (true) {
    servoWrite(2, 40);
    delay(250);
    servoWrite(2, 0);
    delay(250);
  }
}
