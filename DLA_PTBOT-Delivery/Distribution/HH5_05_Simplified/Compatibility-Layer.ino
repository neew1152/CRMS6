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
  ForwardBlock40(numblock, select);
}

void MoveBlock60(float numblock, char select) {
  ForwardBlock60(numblock, select);
}

void MoveBlock80(float numblock, char select) {
  ForwardBlock80(numblock, select);
}

void MoveBlock100(float numblock, char select) {
  ForwardBlock100(numblock, select);
}

void BackBlock40(float numblock, char select) {
  BackwardBlock40(numblock, select);
}

void BackBlock60(float numblock, char select) {
  BackwardBlock60(numblock, select);
}

void BackBlock80(float numblock, char select) {
  BackwardBlock80(numblock, select);
}

void BackBlock100(float numblock, char select) {
  BackwardBlock100(numblock, select);
}