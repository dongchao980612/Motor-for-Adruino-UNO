#ifndef __CAR_H
#define __CAR_H

#include "motor.h"
#include "encoder.h"
#include "LineSensor.h"  // 新增循迹传感器
#include "pins.h"
#include "types.h"

class Car {
public:
    // 硬件对象
    Motor L_motor;
    Motor R_motor;
    Encoder L_encoder;  // 左编码器
    Encoder R_encoder;  // 右编码器
    LineSensor lineSensor;  // 循迹传感器

    // 速度PID参数（左右轮独立）
    const float SPEED_KP = 0.8;
    const float SPEED_KI = 0.2;
    const float SPEED_KD = 0.1;
    // 转向PID参数（基于循迹偏差）
    const float TURN_KP = 30.0;   // 转向比例系数（影响转向幅度）
    const float TURN_KI = 0.5;
    const float TURN_KD = 5.0;

    // 速度PID变量
    float targetSpeed = 300;  // 目标速度（脉冲/秒，需校准）
    float L_speedError, L_prevError, L_integral;
    float R_speedError, R_prevError, R_integral;

    // 转向PID变量
    int turnError, turnPrevError, turnIntegral;

    unsigned long lastUpdateTime;
    const int PID_INTERVAL = 20;  // PID计算周期（ms）

public:
    // 构造函数：初始化所有硬件
    Car() : 
        L_motor(LDIR1, LDIR2, LPWM),
        R_motor(RDIR1, RDIR2, RPWM),
        L_encoder(L_ENA, L_ENB),  // 左编码器引脚（pins.h定义）
        R_encoder(R_ENA, R_ENB)   // 右编码器引脚
    {}

    void begin() {
        L_motor.begin();
        R_motor.begin();
        L_encoder.begin();
        R_encoder.begin();
        lineSensor.begin();
        stop();
        lastUpdateTime = millis();
        resetPID();
    }

    // 重置PID变量
    void resetPID() {
        L_speedError = L_prevError = L_integral = 0;
        R_speedError = R_prevError = R_integral = 0;
        turnError = turnPrevError = turnIntegral = 0;
    }

    // 设置目标速度（脉冲/秒）
    void setTargetSpeed(float speed) {
        targetSpeed = speed;
        resetPID();
    }

    // 循迹PID主循环（需在loop中频繁调用）
    void trackLine() {
        unsigned long now = millis();
        if (now - lastUpdateTime < PID_INTERVAL) return;
        lastUpdateTime = now;

        // 1. 更新传感器数据
        lineSensor.update();
        int deviation = lineSensor.getDeviation();  // 获取循迹偏差

        // 2. 计算转向PID输出（根据偏差调整左右轮速度差）
        float turnAdjust = calculateTurnPID(deviation);

        // 3. 计算左右轮目标速度（基础速度±转向调整）
        float L_target = targetSpeed - turnAdjust;  // 左偏时左轮减速、右轮加速
        float R_target = targetSpeed + turnAdjust;
        L_target = constrain(L_target, 0, 500);  // 限制最大速度
        R_target = constrain(R_target, 0, 500);

        // 4. 计算速度PID输出（稳定实际转速）
        float L_pwm = calculateSpeedPID(L_encoder.getSpeed(PID_INTERVAL), L_target, 
                                       L_speedError, L_prevError, L_integral);
        float R_pwm = calculateSpeedPID(R_encoder.getSpeed(PID_INTERVAL), R_target, 
                                       R_speedError, R_prevError, R_integral);

        // 5. 控制电机
        setSpeed(L_pwm, R_pwm);
    }

    // 转向PID计算（输入：循迹偏差，输出：速度调整量）
    float calculateTurnPID(int deviation) {
        turnError = deviation;  // 目标偏差为0（居中）

        // 积分项（限制饱和）
        turnIntegral += turnError * (PID_INTERVAL / 1000.0);
        turnIntegral = constrain(turnIntegral, -50, 50);

        // 微分项（抑制震荡）
        float derivative = (turnError - turnPrevError) / (PID_INTERVAL / 1000.0);

        turnPrevError = turnError;

        // 输出转向调整量（脉冲/秒）
        return TURN_KP * turnError + TURN_KI * turnIntegral + TURN_KD * derivative;
    }

    // 速度PID计算（输入：当前速度、目标速度，输出：PWM值）
    float calculateSpeedPID(float current, float target, 
                          float& error, float& prevError, float& integral) {
        error = target - current;

        // 积分项
        integral += error * (PID_INTERVAL / 1000.0);
        integral = constrain(integral, -100, 100);

        // 微分项
        float derivative = (error - prevError) / (PID_INTERVAL / 1000.0);

        prevError = error;

        // 输出PWM（0-255）
        return constrain(SPEED_KP * error + SPEED_KI * integral + SPEED_KD * derivative, 0, 255);
    }

    // 控制电机（复用原有方法）
    void setSpeed(int16_t leftSpeed, int16_t rightSpeed) {
        if (leftSpeed >= 0) L_motor.forward(leftSpeed);
        else L_motor.backward(-leftSpeed);

        if (rightSpeed >= 0) R_motor.forward(rightSpeed);
        else R_motor.backward(-rightSpeed);
    }

    void stop() {
        L_motor.stop();
        R_motor.stop();
    }
};

#endif