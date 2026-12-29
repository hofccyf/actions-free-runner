
#include "film.hpp"
// Zhiyuma S5 previz: giant Thor right attacks, Rere left gold shield. 10s.
void stage(Scene& s, Beat& t) {
    double u = t.u;
    double atk = smooth(0.35, 0.55, u) - smooth(0.75, 0.95, u); // strike in/out
    s.camera({-4, 8, 85}, {4, 20, 0}, 32);
    s.group = GROUND;
    s.box({}, {0, -0.1, -10}, {300, 0.2, 160}, 0x4a6b3f);
    s.group = SET;
    for (int i = -14; i <= 14; i++) {
        double x = i * 4.0 + noise(i + 50) * 2.0;
        double z = -6.0 - noise(i + 90) * 14.0;
        double h = 7.0 + noise(i + 7) * 5.0;
        s.box({}, {x, h / 2, z}, {0.5, h, 0.5}, 0x5a4632);
        s.ball({}, {x, h + 1.5, z}, {2.2, 2.8, 2.2}, 0x2e5d33);
    }
    s.ball({}, {-45, 0, -70}, {38, 26, 20}, 0x6b7f8e);
    s.ball({}, {40, 0, -80}, {45, 32, 22}, 0x5d7182);
    if (s.empty) return;
    // Rere left foreground floating, drifts back half body on hit
    double rx = -16 - atk * 1.2;
    double ry = 14 + sin(t.seconds * 1.5) * 0.3;
    s.group = SECOND;
    s.ball({}, {rx, ry, 10}, {0.35, 0.35, 0.35}, 0xf2c14e);
    s.box({}, {rx, ry - 0.85, 10}, {0.7, 1.1, 0.45}, 0xd4a017);
    s.box({}, {rx, ry - 1.7, 10}, {0.95, 0.7, 0.6}, 0xb8860b);
    // Shield appears same frame as strike
    if (atk > 0.05) {
        s.group = FX;
        for (int k = 0; k < 5; k++) s.ball({}, {rx + 2.0 + k * 0.35, ry - 0.8, 10}, {0.2, 2.6 - k * 0.3, 2.6 - k * 0.3}, 0xffd700); // lotus layers
    }
    // Giant Thor right, torso+one arm visible, head out of frame top
    s.group = LEAD;
    double H = 57, tx = 18;
    double w = H * 0.22;
    s.box({}, {tx, H * 0.52, 0}, {w, H * 0.62, w * 0.7}, 0x8a3324);
    s.ball({}, {tx - w * 0.1, H * 0.92, 0}, {H * 0.09, H * 0.10, H * 0.09}, 0xe8b88a);
    s.box({}, {tx + w * 0.75, H * 0.55, 0}, {w * 0.32, H * 0.5, w * 0.32}, 0xe8b88a);
    s.box({}, {tx - w * 0.3, H * 0.16, 0}, {w * 0.36, H * 0.34, w * 0.36}, 0x3a3f4a);
    s.box({}, {tx + w * 0.3, H * 0.16, 0}, {w * 0.36, H * 0.34, w * 0.36}, 0x3a3f4a);
    double p1 = sin(t.seconds * 9.0) * atk * 4; s.box({}, {tx - w * 0.75 - atk * 20 + p1, H * 0.6, 4}, {w * 0.32, H * 0.5, w * 0.32}, 0xe8b88a); s.box({}, {tx - w * 0.75 - atk * 20 - p1, H * 0.45, 4}, {w * 0.32, H * 0.5, w * 0.32}, 0xe8b88a); // double fists
}
const Film film{24, {{"S5 attack shield", 240, stage}}};
