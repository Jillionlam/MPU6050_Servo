#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <ESP32Servo.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

Servo servo;
const int servoPin = 16;
const float nguong = 45.0;

void setup() {
  Serial.begin(115200);

  while(!Serial)
    delay(20);
    if (!mpu.begin()){
      while(1){
        delay(20);
      }
    }
  servo.attach(servoPin);
  servo.write(90);

}

void loop() {
  sensors_event_t acc, gyro, temp;
  mpu.getEvent(&acc, &gyro, &temp);
  //CT đô sang s: (radian/s *180/pi)
  float gx = abs(gyro.gyro.x * 180 / PI);
  float gy = abs(gyro.gyro.y * 180 / PI);
  float gz = abs(gyro.gyro.z * 180 / PI);
  Serial.print(gx);
  Serial.print(gy);
  Serial.print(gz);
  if (gx > nguong || gy > nguong || gz > nguong){
    servo.write(0);
    delay(100);
    servo.write(180); 
    delay(100); 
    servo.write(0);
    delay(100);
  } else{
    servo.write(90);
  }
  delay(200);
}
