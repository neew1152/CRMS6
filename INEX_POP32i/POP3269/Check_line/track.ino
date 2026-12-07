void track_time(int speed,int time){ 
  //เกาะเส้นแบบกำหนดเวลา ใส่ความเร็ว,ระยะเวลาที่เดิน 1000=1วิ
  long EndTime = millis() + time; // จะได้เวลาที่ end
  while(millis() <= EndTime){ // เงื่อนไขเป็นจริง ทำ
  // ถ้าเป็นเท็จจะออก loop อัตโนมัติ (ถ้าถึง EndTime ก็จะออก)
    track(speed); // ให้เกาะเส้นไปเรี่อย ๆ เพราะอยู่ใน loop
  }
  ao(); //stop
}
void track_jc(int speed,int fd){  // เกาะเส้น เจอทางแยก หยุด,เดินต่อ fd 
  while(1){ // จะ loop ไปตลอด แล้วใช้ 
    track(speed);// ให้เกาะเส้นไปเรี่อย ๆ 
    if(analog(1) < mid_L || analog(8) < mid_R) { // L หรือ R เจอดำ
      break; // ถ้าเซ็นเซอร์ตัวซ้ายสุด หรือ ตัวขาวสุด เจอดำ จะออก loop
    }
  }
  ao(); //stop
}
void track_jc2(int speed,int fd){  // เกาะเส้น เจอทางแยก หยุด,เดินต่อ fd 
  while(1){ // จะ loop ไปตลอด แล้วใช้ 
    track(speed);// ให้เกาะเส้นไปเรี่อย ๆ 
    if(analog(1) < mid_L || analog(8) < mid_R) { // L หรือ R เจอดำ
      break; // ถ้าเซ็นเซอร์ตัวซ้ายสุด หรือ ตัวขาวสุด เจอดำ จะออก loop
    }
  }
  ao();delay(1000);
  fd2(speed,speed);
  delay(fd); //เดินต่อ
  ao(); //stop
}
