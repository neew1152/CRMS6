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
  int Base = 650;
  int Extend = 485;
  if (numblock == 1) {
    FF(40, Base);
  } else {
    FF(40, Base + Extend * (numblock - 1));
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
  int Base = 515;
  int Extend = 305;
  if (numblock == 1) {
    FF(60, Base);
  } else {
    FF(60, Base + Extend * (numblock - 1));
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

void Forward_100(float numblock) {
  int Base = 400;
  int Extend = 175;
  if (numblock == 1) {
    FF(100, Base);
  } else {
    FF(100, Base + Extend * (numblock - 1));
  }
}

void Forward_100(float numblock, char select) {
  Forward_100(numblock);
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
  int Base = 650;
  int Extend = 485;
  if (numblock == 1) {
    BB(40, Base);
  } else {
    BB(40, Base + Extend * (numblock - 1));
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
  int Base = 515;
  int Extend = 305;
  if (numblock == 1) {
    BB(60, Base);
  } else {
    BB(60, Base + Extend * (numblock - 1));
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

void Backward_100(float numblock) {
  int Base = 400;
  int Extend = 175;
  if (numblock == 1) {
    BB(100, Base);
  } else {
    BB(100, Base + Extend * (numblock - 1));
  }
}

void Backward_100(float numblock, char select) {
  Backward_100(numblock);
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

void MoveBlock40(float numblock) {
  Forward_40(numblock);
}

void MoveBlock40(float numblock, char select) {
  Forward_40(numblock, select);
}

void MoveBlock60(float numblock) {
  Forward_60(numblock);
}

void MoveBlock60(float numblock, char select) {
  Forward_60(numblock, select);
}

void BackBlock40(float numblock) {
  Backward_40(numblock);
}

void BackBlock40(float numblock, char select) {
  Backward_40(numblock, select);
}

void BackBlock60(float numblock) {
  Backward_60(numblock);
}

void BackBlock60(float numblock, char select) {
  Backward_60(numblock, select);
}

void BackwardExtend(int Extend) {
  BB(BackwardExtend_Speed, BackwardExtend_Timer + Extend);
}

void Forward_Chopsticks() {
  FF(Chopsticks_Speed, Chopsticks_Timer);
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

void StockIN(char replaceValue) {
  PutStock(replaceValue);
}

void StockOut(char replaceValue, int Number) {
  PickStock(replaceValue);
}

void KA() {
  BalanceArm('A');
}

void KC() {
  BalanceArm('C');
}

void PickManual(int pick_height) {
  if (pick_height != 0) PickManual(pick_height, pick_can_distance);
  else PickManual(pick_height, pick_can_floor);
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