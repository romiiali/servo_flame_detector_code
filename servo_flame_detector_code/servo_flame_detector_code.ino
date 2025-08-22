  #include <Servo.h>
  Servo myservo;
  
  #define A1 8
  #define A2 9
  #define B1 10
  #define B2 11
  #define EnA 3
  #define EnB 5
  #define buzzer 4
  #define flame_sensor 13
  #define servo 6

  int flame_detected=0;

void setup() {
  // put your setup code here, to run once:
  for(int i=4;i<=6;i++){
    pinMode(i,OUTPUT);
  }
  for(int i=8;i<=11;i++){
    pinMode(i,OUTPUT);
  }

  pinMode(flame_sensor,INPUT);

  Serial.begin(9600);
  myservo.attach(servo);
  myservo.write(90);

}

void loop() {

  //   int right= digitalRead(sensorR);
  //   if(right==0){
  //   forward();
  // }else if(right==1){
  //   turnLeft();
  // }





  if (Serial.available()>0) {
    char command = Serial.read();
    
    switch(command) {
      case 'F':
        forward();
        break;
      case 'B':
        backward();
        break;
      case 'L':
        turnLeft();
        break;
      case 'R':
        turnRight();
        break;
      case 'S':
        stop();
        break;
      case 'W':
        for (int pos=90; pos<=180; pos++){
          if(digitalRead(flame_sensor)==0){flame_detected++;}
          myservo.write(pos);
          delay(15);
        }
        for(int pos=180; pos>=0; pos-=1){
          if(digitalRead(flame_sensor)==0){flame_detected++;}
          myservo.write(pos);
          delay(15);
        }
        if(flame_detected>0){
          for(int i=0; i<=10; i++){
            digitalWrite(buzzer,1);
            delay(100);
            digitalWrite(buzzer,0);
            delay(100);
          }
        flame_detected=0;
        }
        break;
    }
  }
}

void forward(){
  digitalWrite(A1,HIGH);
  digitalWrite(A2,LOW);
  digitalWrite(B1,HIGH);
  digitalWrite(B2,LOW);
  analogWrite(EnA,150);
  analogWrite(EnB,150);
}

void backward(){
  digitalWrite(A1,LOW);
  digitalWrite(A2,HIGH);
  digitalWrite(B1,LOW);
  digitalWrite(B2,HIGH);
  analogWrite(EnA,150);
  analogWrite(EnB,150);
}

void turnLeft(){
  digitalWrite(A1,LOW);
  digitalWrite(A2,LOW);
  digitalWrite(B1,HIGH);
  digitalWrite(B2,LOW);
  analogWrite(EnA,0);
  analogWrite(EnB,150);
}

void turnRight(){
  digitalWrite(A1,HIGH);
  digitalWrite(A2,LOW);
  digitalWrite(B1,LOW);
  digitalWrite(B2,LOW);
  analogWrite(EnA,150);
  analogWrite(EnB,0);
}

void stop(){
  digitalWrite(A1,LOW);
  digitalWrite(A2,LOW);
  digitalWrite(B1,LOW);
  digitalWrite(B2,LOW);
  analogWrite(EnA,0);
  analogWrite(EnB,0);
}




