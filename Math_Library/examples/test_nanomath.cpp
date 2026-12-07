// test_nanomath.cpp - TEST SUITE PARA SA NANOMATH
// GANTO YAN: sinisigurado natin na accurate yung math at di sasabog sa totoong MCU!
#include <cmath>
#include <cstdio>
#include "nanomath.hpp"

namespace {

const float TEST_PI = 3.14159265358979323846f;

bool check(bool cond, const char* name) {
    if (!cond) {
        std::printf("FAIL: %s (aray, check muna yung formula!)\n", name);
        return false;
    }
    return true;
}

} // namespace

int main() {
    bool ok = true;

    // 1) FIXED-POINT Q16.16 : multiply, divide, sqrt, at overflow/zero guards
    {
        nm::q16_t a = nm::q16_from_float(3.25f);
        nm::q16_t b = nm::q16_from_float(-1.5f);
        float prod = nm::q16_to_float(nm::q16_mul(a, b));
        float quot = nm::q16_to_float(nm::q16_div(a, nm::q16_from_float(2.5f)));
        float rt   = nm::q16_to_float(nm::q16_sqrt(nm::q16_from_float(12.25f)));

        ok &= check(std::fabs(prod - (-4.875f)) < 0.001f, "q16_mul");
        ok &= check(std::fabs(quot - 1.3f) < 0.001f, "q16_div");
        ok &= check(std::fabs(rt - 3.5f) < 0.001f, "q16_sqrt");
        ok &= check(nm::q16_add_sat(INT32_MAX - 10, 100) == INT32_MAX, "q16_add_sat_max");
        ok &= check(nm::q16_div(nm::Q16_ONE, 0) == INT32_MAX, "q16_div_zero_guard");
    }

    // 2) FAST TRIG : sin/cos from -2*pi to +2*pi (130 bytes LUT lang to!)
    {
        float max_sin_err = 0.0f;
        float max_cos_err = 0.0f;
        for (int i = -100; i <= 100; ++i) {
            float rad = (float)i * (2.0f * TEST_PI / 100.0f);
            float es = std::fabs(nm::nm_sin(rad) - std::sin(rad));
            float ec = std::fabs(nm::nm_cos(rad) - std::cos(rad));
            if (es > max_sin_err) max_sin_err = es;
            if (ec > max_cos_err) max_cos_err = ec;
        }
        std::printf("Max sin err: %.6f, Max cos err: %.6f\n", max_sin_err, max_cos_err);
        ok &= check(max_sin_err < 0.002f, "nm_sin_accuracy");
        ok &= check(max_cos_err < 0.002f, "nm_cos_accuracy");
    }

    // 3) CORDIC ATAN2 : lahat ng 4 quadrants dapat sakto
    {
        const float ys[8] = {1.0f, 1.0f, -1.0f, -1.0f, 0.5f, -3.2f, 4.0f, 0.0f};
        const float xs[8] = {1.0f, -1.0f, -1.0f, 1.0f, 2.0f, -1.1f, 0.0f, -1.0f};
        float max_atan_err = 0.0f;
        for (int i = 0; i < 8; ++i) {
            float got = nm::nm_atan2(ys[i], xs[i]);
            float ref = std::atan2(ys[i], xs[i]);
            float diff = std::fabs(got - ref);
            if (diff > TEST_PI) diff = 2.0f * TEST_PI - diff;
            if (diff > max_atan_err) max_atan_err = diff;
        }
        std::printf("Max atan2 err: %.6f rad\n", max_atan_err);
        ok &= check(max_atan_err < 0.01f, "nm_atan2_4quadrants");
    }

    // 4) FAST INV-SQRT & SQRT : Quake III magic check
    {
        const float vals[6] = {0.01f, 0.25f, 2.0f, 37.5f, 512.0f, 10000.0f};
        float max_rel = 0.0f;
        for (int i = 0; i < 6; ++i) {
            float v = vals[i];
            float ref_inv = 1.0f / std::sqrt(v);
            float got_inv = nm::nm_inv_sqrt(v);
            float rel_inv = std::fabs(got_inv - ref_inv) / ref_inv;
            float ref_sq = std::sqrt(v);
            float got_sq = nm::nm_sqrt(v);
            float rel_sq = std::fabs(got_sq - ref_sq) / ref_sq;
            if (rel_inv > max_rel) max_rel = rel_inv;
            if (rel_sq > max_rel) max_rel = rel_sq;
        }
        std::printf("Max sqrt/inv_sqrt rel err: %.6f\n", max_rel);
        ok &= check(max_rel < 0.001f, "nm_inv_sqrt_and_sqrt");
    }

    // 5) ADAPTIVE PID : dapat makarating sa setpoint (10.0) nang maayos
    {
        nm::PID pid;
#if NM_USE_FIXED_POINT
        pid.init(nm::q16_from_float(1.5f), nm::q16_from_float(0.8f), nm::q16_from_float(0.05f),
                 nm::q16_from_float(-50.0f), nm::q16_from_float(50.0f));
        nm::q16_t dt = nm::q16_from_float(0.05f);
        nm::q16_t sp = nm::q16_from_float(10.0f);
        nm::q16_t pos = 0;
        for (int step = 0; step < 200; ++step) {
            nm::q16_t u = pid.update(sp, pos, dt);
            pos = nm::q16_add_sat(pos, nm::q16_mul(u, dt));
        }
        float final_err = std::fabs(nm::q16_to_float(pos) - 10.0f);
#else
        pid.init(1.5f, 0.8f, 0.05f, -50.0f, 50.0f);
        float pos = 0.0f;
        for (int step = 0; step < 200; ++step) {
            float u = pid.update(10.0f, pos, 0.05f);
            pos += u * 0.05f;
        }
        float final_err = std::fabs(pos - 10.0f);
#endif
        std::printf("PID final error (fixed=%d): %.6f\n", NM_USE_FIXED_POINT, final_err);
        ok &= check(final_err < 0.05f, "adaptive_pid_converges");
    }

    // 6) ADAPTIVE KALMAN 1D : fake noisy sensor test — dapat kumalma yung signal
    {
        const float noise[16] = {
            0.8f, -0.7f, 0.9f, -0.6f, 0.5f, -0.8f, 0.7f, -0.5f,
            0.6f, -0.9f, 0.4f, -0.7f, 0.8f, -0.4f, 0.5f, -0.6f
        };
        nm::Kalman1D kf;
#if NM_USE_FIXED_POINT
        kf.init(nm::q16_from_float(0.01f), nm::q16_from_float(0.5f), nm::q16_from_float(5.0f));
#else
        kf.init(0.01f, 0.5f, 5.0f);
#endif
        float raw_sse = 0.0f;
        float filt_sse = 0.0f;
        for (int i = 0; i < 32; ++i) {
            float meas = 5.0f + noise[i & 15];
#if NM_USE_FIXED_POINT
            float est = nm::q16_to_float(kf.update(nm::q16_from_float(meas)));
#else
            float est = kf.update(meas);
#endif
            raw_sse += (meas - 5.0f) * (meas - 5.0f);
            filt_sse += (est - 5.0f) * (est - 5.0f);
        }
        std::printf("Kalman1D SSE raw=%.4f, filtered=%.4f\n", raw_sse, filt_sse);
        ok &= check(filt_sse < raw_sse * 0.25f, "adaptive_kalman_reduces_variance");
    }

    // 7) EMAf & EMAShift<3> : dapat smooth na lumapit sa target
    {
        nm::EMAf emaf;
        emaf.init(0.2f, 0.0f);
        nm::EMAShift<3> emas;
        emas.init(0);
        for (int i = 0; i < 40; ++i) {
            emaf.update(100.0f);
            emas.update(1000);
        }
        ok &= check(std::fabs(emaf.y - 100.0f) < 0.05f, "emaf_converges");
        ok &= check(emas.value() >= 985 && emas.value() <= 1000, "emashift_converges");
    }

    // RAM FOOTPRINT CHECK : para kita agad gaano kaliit sa SRAM
    std::printf("Struct RAM footprints (bytes): PIDf=%u, Kalman1Df=%u, EMAf=%u, EMAShift<3>=%u, PID=%u, Kalman1D=%u\n",
                (unsigned)sizeof(nm::PIDf),
                (unsigned)sizeof(nm::Kalman1Df),
                (unsigned)sizeof(nm::EMAf),
                (unsigned)sizeof(nm::EMAShift<3>),
                (unsigned)sizeof(nm::PID),
                (unsigned)sizeof(nm::Kalman1D));

    if (!ok) return 1;
    std::printf("ALL NANOMATH TESTS PASSED! GOOD TO GO (NM_USE_FIXED_POINT=%d)\n", NM_USE_FIXED_POINT);
    return 0;
}
