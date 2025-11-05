#ifndef __LINE_SENSOR_H
#define __LINE_SENSOR_H

#include "Arduino.h"
#include "pins.h"  // 包含传感器引脚定义（如 S1-S5）

class LineSensor {
private:
    const int PINS[5] = {A1, A2, A3, A4, A5};  // 5路红外传感器引脚
    int sensorValues[5];                       // 传感器读数（0=黑，1=白）
    int deviation;                             // 偏差值（-2~2，0为居中）

public:
    void begin() {
        for (int i = 0; i < 5; i++) {
            pinMode(PINS[i], INPUT);  // 假设数字输出传感器（高低电平）
        }
    }

    // 读取传感器并计算偏差
    void update() {
        // 读取传感器值（0=检测到黑线，1=白色地面）
        for (int i = 0; i < 5; i++) {
            sensorValues[i] = digitalRead(PINS[i]);
        }

        // 计算偏差（示例逻辑，需根据实际传感器布局调整）
        // 传感器布局：左2 左1 中 右1 右2 → 对应权重：-2 -1 0 +1 +2
        int sum = 0;
        int count = 0;
        for (int i = 0; i < 5; i++) {
            if (sensorValues[i] == 0) {  // 检测到黑线
                sum += (i - 2);  // 中为0，左为负，右为正
                count++;
            }
        }
        deviation = (count == 0) ? deviation : sum / count;  // 避免除0
    }

    // 获取偏差值（-2：严重左偏，0：居中，+2：严重右偏）
    int getDeviation() {
        return deviation;
    }
};

#endif