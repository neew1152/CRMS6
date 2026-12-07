#include <puppybot6.h>
int selection_Encoder = 1;
#include "PuppyBotIMU.h"
#include "PuppyBotTurnPID.h"

int S0, S1, S2, S3;
int status_check;
int Encoder;

void setup() {
  S0 = (840 + 180) / 2;
  S1 = (695 + 125) / 2;
  S2 = (480 + 100) / 2;
  S3 = (610 + 200) / 2;
  delay(2000);
  puppybot6_setup();
  tft_.setRotation(3);
  Serial.begin(115200);
  Serial.print("Runing.....4");
  delay(1000);
  set_data_for_turnDirection(1, 20, 45, 2, 0.8);
  Serial.println();
  init_encoder(1);

  servoRun(1, 60);

  wait_SW1();
  delay(800);
  Operation();
  // Experiment();
}

void loop() {
  printText(0, 0, "Yaw=", 2, ST7735_WHITE);
  printNumber(100, 0, yaw_loop1, 2, ST7735_WHITE, ST7735_RED);
  printText(0, 50, "Distace=", 2, ST7735_WHITE);
  printNumber(100, 50, get_pulse_Encoder(1), 2, ST7735_WHITE, ST7735_RED);
}