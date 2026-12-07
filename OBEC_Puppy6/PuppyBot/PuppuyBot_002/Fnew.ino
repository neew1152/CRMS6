void armUp_delay(int delay1){ /*แขนขึ้นนับเวลา*/
  motor(3,  50);
  delay(delay1); // 150
  motor(3,0);delay(300);
}
void armdonw_delay(int delay1){ /*แขนลงนับเวลา*/
  motor(3, -20);
  delay(delay1);  // 150
  motor(3,0);
}