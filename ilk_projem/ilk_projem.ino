#include <Servo.h>

Servo sg90;
int i=70;
void setup(){

  sg90.attach(5);

}
void loop(){

/*
  for(;i<100;i++){

      sg90.write(i);
      delay(100);

  }
  if(i==100){
    for(;i>70;i--){
      sg90.write(i);
      delay(100);
    }
  }
*/
}
