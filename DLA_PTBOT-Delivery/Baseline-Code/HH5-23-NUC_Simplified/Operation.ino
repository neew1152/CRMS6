// SetBack Timer: In Block 125, Out Block 150 ± 25
// SetFront Timer: In Block 175, Out Block 200

void Operation() {
  Mission_1();
  Mission_2();
  Mission_3();
  Mission_4();
}

void Mission_1() {
  BalanceArm('A');
  Backward_60(1, 'L');
  Forward_60(1);
  SetFront(25, 225, 'L');
  SetBack(25, 125);
  Forward_60(1);
  PickManual(0);
  BackwardExtend(0);

  BalanceArm('C');
  Spin('R');
  SetFront(25, 200);
  Backward_60(2.2, 'L');
  Backward_60(2, 'R');
  Backward_Chopsticks();
  SetBack(25, 150, 'R');
  Backward_60(3);
  SetBack(25, 75, 'L');
  Forward_60(2);
  place2Manual(5, 'l', 'r');
}

void Mission_2() {
  BalanceArm('A');
  Backward_60(2);
  SetBack(25, 125, 'R');
  SetBack(25, 125);
  Forward_60(1, 'L');
  PickManual(5);    
  Put_StockAll();

  BalanceArm('A');
  Backward_60(1, 'R');
  Backward_60(1);
  Forward_60(1);
  SetFront(25, 175, 'L');
  Backward_60(1);  
  SetBack(25, 125, 'L');
  PickManual(5);

  BalanceArm('C');
  SetBack(25, 150, 'R');
  SetBack(25, 125);
  Forward_60(2, 'R');
  Forward_60(1, 'R');
  Forward_60(1, 'R');
  Backward_60(1);  
  SetBack(25, 125, 'L');
  place1Manual(10, 'l', 'c');
  Pick_StockLeft();
  place1Manual(10, 'l', 'l');
}

void Mission_3() {
  BalanceArm('C');
  SetBack(25, 125, 'R');
  Forward_60(1);
  SetFront(25, 175, 'R');
  Forward_60(1, 'L');
  Backward_60(1);  
  SetBack(25, 125, 'L');
  Backward_Chopsticks();
  SetBack(25, 125, 'L');
  Backward_60(2, 'R');
  Backward_60(2.1);

  SetBack(25, 150, 'R');
  Backward_60(1);
  SetBack(25, 125, 'R');
  Backward_60(1, 'R');
  Forward_60(1, 'R');
  Backward_60(2);
  SetBack(25, 125, 'R');
  Forward_60(2);
  place1Manual(16, 'r', 'c');
  Pick_StockRight();
  place1Manual(16, 'r', 'r');
}

void Mission_4() {
  BalanceArm('A');
  Backward_60(2);
  SetBack(25, 125, 'L');
  Forward_60(2);
  SetFront(25, 150);
}