void Op(){
  mission_1();
  mission_2();
  mission_3();
  mission_4();
  mission_5();
  mission_6();
}

void mission_1(){
  SetBack(400, 'L');
  armUp_delay(200);
}

void mission_2(){
  FF_SONAR(20, 350, 475); Gripe_Both(); armUp(); BB(60, 2000); armDonw(); armDonw();
  turnByAngle_fix(0, 90);
  SetBack(500);
  FF(60, 2100);
  SetFront(500, 'L');
}

void mission_3(){
  armUp(); armUp(); armUp_delay(100); FF_SONAR(20, 350, 475); Put_Both(); BB(60, 2000); armDonw(); armDonw(); armDonw();
  BB(60, 2100);
  SetBack(400, 'L');
}

void mission_4(){
  FF_SONAR(20, 350, 475); Gripe_Both(); armUp(); BB(60, 2000); armDonw(); armDonw();
  BB(60, 2100, 'L');
  SetBack(500);
  FF(60, 2100, 'R');
  SetBack(500);
}

void mission_5(){
  armUp(); FF_SONAR(20, 350, 475); Put_Left(); BB(60, 2000); armDonw();
  BB(60, 2100);
  SetBack(400, 'L');
}

void mission_6(){

}