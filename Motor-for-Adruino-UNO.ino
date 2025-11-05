#include "Car.h"

Car car;  // 创建小车对象

void setup() {
    Serial.begin(9600);
    car.begin();
    car.setTargetSpeed(300);  // 设置前进基础速度（脉冲/秒）
}

void loop() {
    car.trackLine();  // 持续执行循迹PID控制

    // （可选）打印调试信息
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 100) {
        lastPrint = millis();
        Serial.print("偏差：");
        Serial.print(car.lineSensor.getDeviation());  // 需将lineSensor改为public或提供接口
        Serial.print(" | 左速：");
        Serial.print(car.L_encoder.getSpeed(20));     // 同理，需调整访问权限
        Serial.print(" | 右速：");
        Serial.println(car.R_encoder.getSpeed(20));
    }
}