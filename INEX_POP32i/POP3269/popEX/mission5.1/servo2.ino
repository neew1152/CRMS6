void test_servo (){ // หมุน knob แล้ว servo จะหมุนตามองศาที่แสดงบน lcd
  while(1){
    oled.text(1,0, "Knob= %d ", knob(0, 180));
    oled.show(); 
    servo(1,knob(0, 180)); // servo หมุนไปที่ knob องศา
  }
}

void drop_box(){  // วางกล่อง
  servo(1, 170); // servo 1 หมุนไปที่องศา 170
  delay(1000);  // คอยเป็นเวลา 1 วินาที
  servo(1, 90);  // servo 1 หมุนไปที่องศา 90
}
