#include "car.h"
#include "pins.h"

Car  car;

void setup()
{
  Serial.begin(9600);
  car.begin();
  if(car.m_status==STOP){
    Serial.println("小车初始化成功");
  }
  else{
    Serial.println("小车初始化失败");
  }
}

void loop()
{
  Serial.println("前进:");
  car.forward(500);
  Serial.print("\tstatus = ");
  Serial.println(car.m_status);
  // Serial.print("\tspeed = ");

  delay(1000);

  Serial.println("后退:");
  car.backward(500);
  Serial.print("\tstatus = ");
  Serial.println(car.m_status);
  // Serial.print("\tspeed = ");

  delay(1000);
}