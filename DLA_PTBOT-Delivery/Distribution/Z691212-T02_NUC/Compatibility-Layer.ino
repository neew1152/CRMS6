// API Wrapper Functions

void sf(short ti) {
  SetFront(25, ti);
}

void sb(short ti) {
  SetBack(25, ti);
}

void sf(short ti, char se) {
  SetFront(25, ti, se);
}

void sb(short ti, char se) {
  SetBack(25, ti, se);
}

void Forward_40(float numblock) {
  int n = 470;
  if (numblock == 1) {
    FF(40, 670);
  } else {
    FF(40, 680 + n * (numblock - 1));
  }
}

void Forward_40(float numblock, char select) {
  Forward_40(numblock);
  delay(delayALL);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void Forward_60(float numblock) {
  int s = 515;
  int n = 305;
  if (numblock == 1) {
    FF(60, s);
  } else {
    FF(60, s + n * (numblock - 1));
  }
}

void Forward_60(float numblock, char select) {
  Forward_60(numblock);
  delay(delayALL);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void Backward_40(float numblock) {
  int n = 470;
  if (numblock == 1) {
    BB(40, 670);
  } else {
    BB(40, 680 + n * (numblock - 1));
  }
}

void Backward_40(float numblock, char select) {
  Backward_40(numblock);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void Backward_60(float numblock) {
  int s = 515;
  int n = 305;
  if (numblock == 1) {
    BB(60, s);
  } else {
    BB(60, s + n * (numblock - 1));
  }
}

void Backward_60(float numblock, char select) {
  Backward_60(numblock);
  delay(delayALL);
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
  delay(delayALL);
}

void MoveBlock40(float numblock, char select) {
  Forward_40(numblock, select);
}

void MoveBlock60(float numblock, char select) {
  Forward_60(numblock, select);
}

void BackBlock40(float numblock, char select) {
  Backward_40(numblock, select);
}

void BackBlock60(float numblock, char select) {
  Backward_60(numblock, select);
}

void BackwardExtend(int Extend) {
  BB(BackwardExtend_Speed, BackwardExtend_Timer + Extend);
}

void Backward_Chopsticks() {
  BB(Chopsticks_Speed, Chopsticks_Timer);
}

void Spin(char select) {
  switch (select) {
    case 'L':
      spinDegree(-90);
      break;
    case 'R':
      spinDegree(90);
      break;
  }
}

void KA() {
  BalanceArm('A');
}

void KC() {
  BalanceArm('C');
}

void dropCanManual(int drop_height, char gripper) {
  dropManual(drop_height, gripper);
}

void placeCan1Manual(int drop_height, char from_gripper, char drop_point) {
  place1Manual(drop_height, from_gripper, drop_point);
}

void placeCan2Manual(int drop_height, char left_gripper, char right_gripper) {
  place2Manual(drop_height, left_gripper, right_gripper);
}