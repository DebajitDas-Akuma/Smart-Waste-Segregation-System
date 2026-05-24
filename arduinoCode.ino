#include <Servo.h>
Servo servoWh; 
Servo servoBl;

//all are digital pins 
int initialAngle = 45;
int s0 = 8;
int s1 = 12;
int s2 = 4;
int s3 = 2;
int out = 7;
unsigned int red, green, blue;
int redVal, greenVal, blueVal;

int irPin = 3;

int moisturePin = A0;

int metalDPin = 13;

int servoWhPin = 10;
int servoBlPin = 9;

int metal = 0;
int plastic = 0;
int organic = 0;


int ENA = 5;   // PWM speed control
int IN1 = 11;
int IN2 = 6;

int speed = 130;

void startMotor(int speed) {
  analogWrite(ENA, 200);
  delay(10);
  analogWrite(ENA, speed);    
}
void stopMotor() {
  analogWrite(ENA, 0);
}
int sortServo(int fromAngle, int toAngle){
  if (fromAngle != toAngle) {  
    Serial.print("MOVING FROM ");
    Serial.print(fromAngle);
    Serial.print(" TO ");
    Serial.println(toAngle);

    if (fromAngle < toAngle) {
      for (int pos = fromAngle; pos <= toAngle; pos++) {
        servoWh.write(pos);
        delay(10);
      }
    }else {
      for (int pos = fromAngle; pos >= toAngle; pos--) {
        servoWh.write(pos);
        delay(10);
      }
    }
    return toAngle;
  }
  return fromAngle;
}


int moisture(){
  int moistureVal = analogRead(moisturePin);
  Serial.print("Moisture Value: ");Serial.println(moistureVal);
  return moistureVal;
}

int minRGB_val(int rgb){
  if(rgb <= 0){
    return 0;
  }
  else{
    return rgb;
  }
}

int* color(){
  //colour sensor code : 
  digitalWrite(s2, LOW);
  digitalWrite(s3, HIGH);
  blue = pulseIn(out, LOW);

  digitalWrite(s2, LOW);
  digitalWrite(s3, LOW);
  red = pulseIn(out, LOW);

  digitalWrite(s2, HIGH);
  digitalWrite(s3, HIGH);
  green = pulseIn(out, LOW);
  
  redVal = minRGB_val(map(red, 15, 380, 255, 0));
  greenVal = minRGB_val(map(green, 15, 380, 255, 0));
  blueVal = minRGB_val(map(blue, 15, 280, 255, 0));

  Serial.println("Color  Pulse    RGB");
  Serial.print("Red   : "); Serial.print(red); Serial.print(",    "); Serial.println(redVal); 
  Serial.print("Green : "); Serial.print(green); Serial.print(",    "); Serial.println(greenVal);
  Serial.print("Blue  : "); Serial.print(blue); Serial.print(",    "); Serial.println(blueVal);

  static int colorRGB[3] = {redVal, greenVal, blueVal};
  return colorRGB; 
}

String evaluationColor(int redVal, int greenVal, int blueVal, int moistureVal){
  // Avoid division by zero
  float r = (float) redVal;
  float g = (float) greenVal;
  float b = (float) blueVal;
  float r_over_b = r / max(1.0f, b);
  float g_over_b = g / max(1.0f, b);
  float brightness = (r + g + b) / 3.0;

  // 1) Wet detection (use moisture primarily)
  if (moistureVal < 300 || brightness < 70.0){
    organic += 1;
    return "wet";
  }

  // 2) Strong organic signature
  if (r_over_b > 1.60 && g_over_b > 1.45){
    organic += 1;
    return "organic";
  }

  // 3) Strong plastic signature
  if (r_over_b < 1.45 && g_over_b < 1.40){
    plastic += 1;
    return "plastic";
  }

=
  if (r_over_b > 1.5 && g_over_b > 1.4){
    organic += 1;
    return "Organic";
  } else if (r_over_b < 1.5 && g_over_b < 1.45){
    plastic += 1;
    return "Plastic";
  }
  return "NA";
}


int sortAngle(int metal, int plastic, int organic){
  if(metal > plastic && metal > organic){       //METAL
    return 180;
  }else if(plastic > metal && plastic > organic){    //PLASTIC
    return 135;
  }else if(organic > plastic && organic > metal){     //ORGANIC 
    return 90;
  }else if( metal == plastic || metal == organic && metal != 0){    //MIXTURE
    return 45;
  }
  return 56;
}

void moistureSensorDeploy(){
  servoBl.write(90);
}
void moistureSensorRetreat(){
  servoBl.write(45);
}


void setup() {
  // put your setup code here, to run once
  Serial.begin(9600);

  pinMode(s0, OUTPUT);
  pinMode(s1, OUTPUT);
  pinMode(s2, OUTPUT);
  pinMode(s3, OUTPUT);
  pinMode(out, INPUT);
  digitalWrite(s0, HIGH);
  digitalWrite(s1, LOW);

  pinMode(irPin, INPUT);digitalWrite(irPin, LOW);

  pinMode(metalDPin, INPUT);

  servoWh.attach(servoWhPin);
  servoBl.attach(servoBlPin);  
  servoWh.write(initialAngle);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  startMotor(speed);
}

void loop() {
  servoWh.write(45);
  moistureSensorRetreat();


  Serial.println("______________________________________");
  Serial.println("---------------------------------------");
  Serial.print("Room "); int roomMoisture = moisture();
  int ir = digitalRead(irPin);
  Serial.print("IR : "); Serial.println(ir);
  

  int metalD = digitalRead(metalDPin);
  if(metalD == HIGH){
    moistureSensorRetreat();
    metal += 1;
    Serial.println("Metal : Detected ");
    stopMotor();
    delay(1000);
    startMotor(speed);
  }else{
    Serial.println("Metal : Not-Dectected");
  }

  if(ir == 0 ){
    delay(80);
    stopMotor();

    int* RGB = color();
    


    if(metalD == LOW){
      delay(2000);
      startMotor(speed);
      delay(1000);
      stopMotor();
      moistureSensorDeploy();
      delay(1000);

      int objMoistureVal = moisture();
      Serial.print("Evaluation of Color : "); Serial.println(evaluationColor(RGB[0], RGB[1], RGB[2], objMoistureVal));
      delay(100);
      moistureSensorRetreat();
      delay(1000);
      startMotor(speed);

      Serial.print("evaluation of Moiture : ");
      if(objMoistureVal < 300){
        organic += 1;
        Serial.println("Organic, ");
      }else{
        Serial.println("Not-Organic, ");
      }
    }
  }

  if(metal != 0 || plastic != 0 || organic != 0){
    int finalAngle = sortAngle(metal, plastic, organic);
    Serial.print("sorter turning angle : "); Serial.println(finalAngle);
    Serial.print("Metal Value : "); Serial.println(metal);
    Serial.print("Plastic Value : "); Serial.println(plastic);
    Serial.print("Organic Value : "); Serial.println(organic);

    initialAngle = sortServo(initialAngle, finalAngle);

    servoWh.write(finalAngle);
    delay(3000);
    Serial.println("______________________________________");
  }
  metal = 0; plastic = 0; organic = 0;
}

