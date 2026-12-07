void ssl(int speed){  // หมุนซ้ายด้วยความเร็ว speed 30 จนเจอเส้น
  sl(30);delay(500); // ให้หมุนไป 45 องศาก่อน
  while(analog(1)>mid_L){sl(speed);} // a1 เจอขาวทำ sr จนเจอดำ 
  while(analog(3)>mid_l){sl(speed);} // a3 เจอขาวทำ sr จนเจอดำ 
  while(analog(3)<mid_l){sl(speed);}
  ao(); //stop
}
void ssr(int speed){  // หมุนขวาจนเจอเส้น
   sr(30);delay(500); // ให้หมุนไป 45 องศาก่อน
  while(analog(8)>mid_R){sr(speed);} // a8 เจอขาวทำ sr จนเจอดำ 
  while(analog(6)>mid_r){sr(speed);} // a6 เจอขาวทำ sr จนเจอดำ 
  while(analog(6)<mid_r){sr(speed);}
  ao(); //stop
}