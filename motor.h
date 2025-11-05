#ifndef __Motor_H
#define __Motor_H

#include "Arduino.h"
#include "types.h"

class Motor
{
public:
    Motor(unsigned int IN1, unsigned int IN2, unsigned int PWM)
    {
        m_in1 = IN1;
        m_in2 = IN2;
        m_pwm = PWM;
        m_speed = 0;
    }
    ~Motor()
    {
    }
    void setSpeed(int speed)
    {
        m_speed = speed;
    }
    int getSpeed()
    {
        return m_speed;
    }
    void begin()
    {
        m_speed = 0;
        pinMode(m_in1, OUTPUT);
        pinMode(m_in2, OUTPUT);
        pinMode(m_pwm, OUTPUT);
        analogWrite(m_pwm, 0);
        m_isAttached = TRUE;
    }

    void forward(int speed)
    {
        m_staus = FORWARD;
        m_speed = constrain(speed, 0, 255);
        digitalWrite(m_in1, HIGH);
        digitalWrite(m_in2, LOW);
        analogWrite(m_pwm, constrain(speed, 0, 255));
    }

    void backward(int speed)
    {
        m_staus = BACKWARD;
        m_speed = constrain(speed, 0, 255);
        digitalWrite(m_in1, LOW);
        digitalWrite(m_in2, HIGH);
        analogWrite(m_pwm, constrain(speed, 0, 255));
    }

    void stop()
    {
        m_speed = 0;
        digitalWrite(m_in1, LOW);
        digitalWrite(m_in2, LOW);
        analogWrite(m_pwm, 0);
    }

public:
    unsigned int m_in1, m_in2, m_pwm;
    int m_speed = 0;
    bool m_isAttached = FALSE;
    bool m_staus = STOP;
};
#endif