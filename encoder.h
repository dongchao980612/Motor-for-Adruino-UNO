#ifndef __ENCODER_H
#define __ENCODER_H

#include "Arduino.h"
#include "types.h"

class Encoder {
private:
    long long m_encoderCount = 0;
    unsigned int m_A_pin;
    unsigned int m_B_pin;
    // 移除单例，改为每个实例独立
    static Encoder* instances[2];  // 最多支持2个编码器（左右轮）
    static int instanceCount;      // 实例索引
    int m_index;                   // 当前实例索引

    // 中断处理函数（静态，通过索引找到对应实例）
    static void ENA_IRQ0() { instances[0]->updateA(); }
    static void ENA_IRQ1() { instances[1]->updateA(); }
    static void ENB_IRQ0() { instances[0]->updateB(); }
    static void ENB_IRQ1() { instances[1]->updateB(); }

public:
    // 构造函数：初始化引脚
    Encoder(unsigned int apin, unsigned int bpin) : m_A_pin(apin), m_B_pin(bpin) {
        m_index = instanceCount++;
        instances[m_index] = this;  // 绑定实例到静态数组
    }

    void begin() {
        m_encoderCount = 0;
        pinMode(m_A_pin, INPUT_PULLUP);
        pinMode(m_B_pin, INPUT_PULLUP);

        // 根据实例索引绑定中断（仅支持2个实例）
        if (m_index == 0) {
            attachInterrupt(digitalPinToInterrupt(m_A_pin), ENA_IRQ0, CHANGE);
            attachInterrupt(digitalPinToInterrupt(m_B_pin), ENB_IRQ0, CHANGE);
        } else if (m_index == 1) {
            attachInterrupt(digitalPinToInterrupt(m_A_pin), ENA_IRQ1, CHANGE);
            attachInterrupt(digitalPinToInterrupt(m_B_pin), ENB_IRQ1, CHANGE);
        }
    }

    // 获取计数（带中断保护）
    long long getCount() {
        noInterrupts();
        long long count = m_encoderCount;
        interrupts();
        return count;
    }

    // 计算转速（脉冲/秒），需定期调用
    float getSpeed(unsigned long intervalMs) {
        static long long lastCount = 0;
        long long currentCount = getCount();
        long long delta = currentCount - lastCount;
        lastCount = currentCount;
        return (float)delta / intervalMs * 1000;  // 转换为脉冲/秒
    }

    void resetCount() {
        noInterrupts();
        m_encoderCount = 0;
        interrupts();
    }

private:
    void updateA() {
        int a = digitalRead(m_A_pin);
        int b = digitalRead(m_B_pin);
        m_encoderCount += (a != b) ? 1 : -1;  // 正向+1，反向-1（需校准）
    }

    void updateB() {
        int a = digitalRead(m_A_pin);
        int b = digitalRead(m_B_pin);
        m_encoderCount += (a == b) ? 1 : -1;  // 与A相互补（需校准）
    }
};

// 初始化静态成员
Encoder* Encoder::instances[2] = {nullptr, nullptr};
int Encoder::instanceCount = 0;

#endif