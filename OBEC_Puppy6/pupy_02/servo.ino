void dow_F(){  // ปล่อยลูกบาต หน้า
    delay(1000);
    servoRun(1,180);
    delay(100);
    servoRun(1,90);
    delay(1000);
}
void dow_B(){ // ปล่อยลูกบาต หลัง
    delay(1000);
    servoRun(2,5);
    delay(100);
    servoRun(2,90);
    delay(1000);
}
void servo_test(){
    delay(1000);
    servoRun(1,180);
     delay(100);
    servoRun(1,90);
    delay(1000);
    servoRun(2,5);
    delay(100);
    servoRun(2,90);
    delay(1000);
 
}