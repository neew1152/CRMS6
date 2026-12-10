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

void MoveBlock40(float numblock, char select) {
  Forward_40(numblock, select);
}

void MoveBlock60(float numblock, char select) {
  Forward_60(numblock, select);
}

void MoveBlock80(float numblock, char select) {
  Forward_80(numblock, select);
}

void MoveBlock100(float numblock, char select) {
  Forward_100(numblock, select);
}

void BackBlock40(float numblock, char select) {
  Backward_40(numblock, select);
}

void BackBlock60(float numblock, char select) {
  Backward_60(numblock, select);
}

void BackBlock80(float numblock, char select) {
  Backward_80(numblock, select);
}

void BackBlock100(float numblock, char select) {
  Backward_100(numblock, select);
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
