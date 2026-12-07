#pragma once
// nm_filters.hpp - CONTROL AT SENSOR FILTERS
// GANTO YAN: maingay yung sensor readings mo? O nag-wiggle yung motor/drone mo?
// Nandito na PID (28 B), 1D Kalman (16 B), EMAf (8 B), at EMAShift (4 B lang sa RAM!).

#include "nm_config.hpp"
#include <stdint.h>

// SMART INCLUDE : kung AVR/fixed-point mode o nandiyan si nm_fixed.hpp, isama natin!
#if NM_USE_FIXED_POINT
    #include "nm_fixed.hpp"
    #define NM_HAS_FIXED 1
#elif defined(__has_include)
    #if __has_include("nm_fixed.hpp")
        #include "nm_fixed.hpp"
        #define NM_HAS_FIXED 1
    #else
        #define NM_HAS_FIXED 0
    #endif
#else
    #include "nm_fixed.hpp"
    #define NM_HAS_FIXED 1
#endif

namespace nm {

// PID CONTROLLER (FLOAT) : 28 bytes RAM lang, may anti-windup na para di mag-overshoot nang malala
struct PIDf {
    float kp;         // Proportional gain (lakas ng reaction sa error)
    float ki;         // Integral gain (pampatanggal ng steady-state error)
    float kd;         // Derivative gain (pampreno para di lumagpas)
    float out_min;    // Minimum output clamp
    float out_max;    // Maximum output clamp
    float integral;   // Naipong error over time
    float prev_err;   // Last error para sa derivative

    void init(float p, float i, float d, float min_out, float max_out) {
        kp = p;
        ki = i;
        kd = d;
        out_min = min_out;
        out_max = max_out;
        integral = 0.0f;
        prev_err = 0.0f;
    }

    void reset() {
        integral = 0.0f;
        prev_err = 0.0f;
    }

    float update(float setpoint, float measured, float dt) {
        if (dt <= 0.0f) return 0.0f;   // Bawal 0 o negative time, di tayo time traveler
        float err = setpoint - measured;
        float p_term = kp * err;
        float d_term = kd * (err - prev_err) / dt;
        prev_err = err;

        float next_int = integral + err * dt;
        float i_term = ki * next_int;
        float raw = p_term + i_term + d_term;

        // ANTI-WINDUP : pag sagad na sa limit, wag na dagdagan integral para di mag-wild
        if (raw > out_max) {
            if (err < 0.0f) integral = next_int;
            return out_max;
        }
        if (raw < out_min) {
            if (err > 0.0f) integral = next_int;
            return out_min;
        }
        integral = next_int;
        return raw;
    }
};

// 1D KALMAN FILTER (FLOAT) : 16 bytes RAM — pang-kalma ng maingay na ADC/ultrasonic/IMU sensor
struct Kalman1Df {
    float q;   // Process noise (gaano kabilis magbago yung totoong signal)
    float r;   // Measurement noise (gaano ka-chismoso/maingay yung sensor mo)
    float x;   // Current best guess
    float p;   // Uncertainty ng guess natin

    void init(float proc_q, float meas_r, float initial_x, float initial_p = 1.0f) {
        q = proc_q;
        r = meas_r;
        x = initial_x;
        p = initial_p;
    }

    float update(float measurement) {
        p += q;
        float denom = p + r;
        float k = (denom > 0.0f) ? (p / denom) : 0.0f;   // Kalman gain
        x += k * (measurement - x);
        p *= (1.0f - k);
        return x;
    }
};

// EMA LOW-PASS (FLOAT) : 8 bytes RAM — mas simple sa Kalman, good enough for most sensors!
struct EMAf {
    float alpha;   // Smoothing factor (0.0 = frozen, 1.0 = walang filter)
    float y;       // Filtered output

    void init(float a, float initial = 0.0f) {
        alpha = nm_fclamp(a, 0.0f, 1.0f);
        y = initial;
    }

    float update(float x) {
        y += alpha * (x - y);
        return y;
    }
};

// SHIFT-EMA (INTEGER) : 4 BYTES RAM LANG! Walang float, walang division — pure bit-shift!
// Example: EMAShift<3> -> parang alpha = 1/8 (0.125). Sobrang bilis kahit sa Arduino Uno!
template <uint8_t Shift>
struct EMAShift {
    int32_t acc;

    void init(int32_t initial = 0) {
        acc = (int32_t)((uint32_t)initial << Shift);
    }

    int32_t update(int32_t x) {
        int32_t cur = (acc >= 0) ? (acc >> Shift) : -((-acc) >> Shift);
        acc += (x - cur);
        return (acc >= 0) ? (acc >> Shift) : -((-acc) >> Shift);
    }

    int32_t value() const {
        return (acc >= 0) ? (acc >> Shift) : -((-acc) >> Shift);
    }
};

#if NM_HAS_FIXED
// PID CONTROLLER (Q16.16) : same 28 bytes RAM, pero zero floats! Pang-AVR / no-FPU MCUs
struct PIDq16 {
    q16_t kp;
    q16_t ki;
    q16_t kd;
    q16_t out_min;
    q16_t out_max;
    q16_t integral;
    q16_t prev_err;

    void init(q16_t p, q16_t i, q16_t d, q16_t min_out, q16_t max_out) {
        kp = p;
        ki = i;
        kd = d;
        out_min = min_out;
        out_max = max_out;
        integral = 0;
        prev_err = 0;
    }

    void reset() {
        integral = 0;
        prev_err = 0;
    }

    q16_t update(q16_t setpoint, q16_t measured, q16_t dt) {
        if (dt <= 0) return 0;
        q16_t err = q16_sub_sat(setpoint, measured);
        q16_t p_term = q16_mul(kp, err);
        q16_t d_term = q16_mul(kd, q16_div(q16_sub_sat(err, prev_err), dt));
        prev_err = err;

        q16_t next_int = q16_add_sat(integral, q16_mul(err, dt));
        q16_t i_term = q16_mul(ki, next_int);
        q16_t raw = q16_add_sat(q16_add_sat(p_term, i_term), d_term);

        if (raw > out_max) {
            if (err < 0) integral = next_int;
            return out_max;
        }
        if (raw < out_min) {
            if (err > 0) integral = next_int;
            return out_min;
        }
        integral = next_int;
        return raw;
    }
};

// 1D KALMAN FILTER (Q16.16) : 16 bytes RAM, fixed-point version para mabilis kahit walang FPU
struct Kalman1Dq16 {
    q16_t q;
    q16_t r;
    q16_t x;
    q16_t p;

    void init(q16_t proc_q, q16_t meas_r, q16_t initial_x, q16_t initial_p = Q16_ONE) {
        q = proc_q;
        r = meas_r;
        x = initial_x;
        p = initial_p;
    }

    q16_t update(q16_t measurement) {
        p = q16_add_sat(p, q);
        q16_t denom = q16_add_sat(p, r);
        q16_t k = (denom > 0) ? q16_div(p, denom) : 0;
        x = q16_add_sat(x, q16_mul(k, q16_sub_sat(measurement, x)));
        p = q16_mul(Q16_ONE - k, p);
        return x;
    }
};
#endif // NM_HAS_FIXED

// ADAPTIVE ALIASES : ikaw na bahala tumawag ng nm::PID o nm::Kalman1D,
// automatic na pipiliin ng library kung fixed-point o float based sa board mo!
#if NM_USE_FIXED_POINT && NM_HAS_FIXED
    using PID      = PIDq16;
    using Kalman1D = Kalman1Dq16;
#else
    using PID      = PIDf;
    using Kalman1D = Kalman1Df;
#endif

} // namespace nm
