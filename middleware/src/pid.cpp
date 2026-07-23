#include "pid.h"

pid::pid(float _kp, float _ki, float _kd,
         float _ts, float _out_min, float _out_max)
    : kp(_kp), ki_cont(_ki / _ts), kd_cont(_kd * _ts),
      ts(_ts), out_min(_out_min), out_max(_out_max)
{
    reset();
}

void pid::reset(void)
{
    state[0] = 0.0f;
    state[1] = 0.0f;
    state[2] = 0.0f;
    sync_gains();
}

void pid::set_gains(float _kp, float _ki, float _kd)
{
    kp = _kp;
    ki_cont = _ki / ts;
    kd_cont = _kd * ts;
    sync_gains();
}

void pid::set_ts(float _ts)
{
    ts = _ts;
    sync_gains();
}

void pid::set_limits(float _min, float _max)
{
    out_min = _min;
    out_max = _max;
}

void pid::sync_gains(void)
{
    ki = ki_cont * ts;
    kd = kd_cont / ts;
}

float pid::calculate(float setpoint, float measurement)
{
    float error = setpoint - measurement;

    float p_term = kp * (error - state[0]);
    float d_term = kd * (error - 2.0f * state[0] + state[1]);

    float out = state[2] + p_term + d_term;

    if ((out >= out_max && error > 0.0f) || (out <= out_min && error < 0.0f))
    {
        state[1] = state[0];
        state[0] = error;
        state[2] = (out > out_max) ? out_max : out_min;
        return state[2];
    }

    out += ki * error;

    if (out > out_max)
        out = out_max;
    else if (out < out_min)
        out = out_min;

    state[1] = state[0];
    state[0] = error;
    state[2] = out;

    return out;
}
