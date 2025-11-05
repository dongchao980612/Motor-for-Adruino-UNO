#ifndef __CAR_H
#define __CAR_H

#include "motor.h"  // 假设该库包含 Motor 类的定义
#include "pins.h"   // 包含引脚定义（如 LDIR1、RDIR2 等）
#include "types.h"  // 包含自定义类型（如果需要）

class Car  // 类名首字母大写更规范
{
public:  // 私有成员变量（内部使用，对外隐藏）
    Motor L_motor;  // 左电机对象（先声明，在构造函数中初始化）
    Motor R_motor;  // 右电机对象
    int m_status=STOP   ;

public:
    // 构造函数：初始化电机（传入引脚参数）
    Car() : L_motor(LDIR1, LDIR2, LPWM), R_motor(RDIR1, RDIR2, RPWM) {
        // 初始化电机（调用 Motor 类的 begin 方法）
        L_motor.begin();
        R_motor.begin();
    }

    // 初始化小车（可添加额外初始化逻辑）
    void begin() {
        // 例如：设置初始速度为 0、初始化其他传感器等
        stop();  // 确保小车启动时处于停止状态
    }

    // 前进（左右电机正转，速度范围根据 Motor 类定义，这里假设 0-255）
    void forward(uint8_t speed) {
        m_status=FORWARD;
        L_motor.forward(speed);
        R_motor.forward(speed);
    }

    // 后退（左右电机反转）
    void backward(uint8_t speed) {
        m_status=BACKWARD   ;
        L_motor.backward(speed);
        R_motor.backward(speed);
    }

    // 左转（左电机停，右电机正转；或左慢右快，根据需求调整）
    void turnLeft(uint8_t speed) {
        L_motor.stop();
        R_motor.forward(speed);
        // 或更灵活的实现：L_motor.forward(speed/2); R_motor.forward(speed);
    }

    // 右转（右电机停，左电机正转）
    void turnRight(uint8_t speed) {
        R_motor.stop();
        L_motor.forward(speed);
        // 或更灵活的实现：R_motor.forward(speed/2); L_motor.forward(speed);
    }

    // 停止（左右电机刹车或释放）
    void stop() {
           m_status=STOP   ;
        L_motor.stop();
        R_motor.stop();
    }

    // 自定义速度控制（单独设置左右电机速度，支持正负值表示方向）
    void setSpeed(int16_t leftSpeed, int16_t rightSpeed) {
        // 假设 speed 为正表示正转，负表示反转，绝对值为速度大小（0-255）
        if (leftSpeed >= 0) {
            L_motor.forward(constrain(leftSpeed, 0, 255));
        } else {
            L_motor.backward(constrain(-leftSpeed, 0, 255));
        }

        if (rightSpeed >= 0) {
            R_motor.forward(constrain(rightSpeed, 0, 255));
        } else {
            R_motor.backward(constrain(-rightSpeed, 0, 255));
        }
    }
};

#endif