void menu() {
  while (SW_OK() == 0) {
    x = knob(5);
    oled.text(2, 0, "%d   ", x);
    oled.show();
  }
  domenu();
}
void domenu() {
  if (x == 0) {

  } else if (x == 1) {
    start3();
    mission1 ();
  } else if (x == 2) {
    start3();
    mission2 ();
  } else if (x == 3) {
    start3();
    mission3 ();
  } else if (x == 4) {
    start3();
    mission4 ();
  } else if (x == 5) {
    start3();
    mission5 ();
  }
}