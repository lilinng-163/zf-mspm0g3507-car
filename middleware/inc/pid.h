#pragma once

class pid
{
public:
    pid(float _kp, float _ki, float _kd,
        float _ts, float _out_min = 0.0f, float _out_max = 1.0f);

    void reset(void);
    void set_gains(float _kp, float _ki, float _kd);
    void set_ts(float _ts);
    void set_limits(float _min, float _max);
    float calculate(float setpoint, float measurement);

    float get_kp(void) const { return kp; }
    float get_ki(void) const { return ki; }
    float get_kd(void) const { return kd; }

private:
    void sync_gains(void);

    float kp;
    float ki_cont;
    float kd_cont;
    float ts;
    float ki;
    float kd;
    float state[3];
    float out_min;
    float out_max;
};
