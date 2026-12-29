#include "film.hpp"
// Zhiyuma S1 previz: Thor runs in forest, looks up, sees Rere floating left,
// transforms giant while charging left. 10s, one shot, low camera.
void stage(Scene& s, Beat& t) {
    double u = t.u;
    double grow = smooth(0.30, 0.80, u);
    double H = 1.8 + grow * 55.0;
    double tx = 14.0 - 10.0 * smooth(0.0, 0.35, u) - 6.0 * smooth(0.35, 1.0, u);
    double bob = fabs(sin(t.seconds * 6.0)) * 0.12 * (H / 1.8) * (1.0 - grow * 0.7);
    double camZ = 26.0 + grow * 55.0;
    double camY = 1.6 + grow * 10.0;
    double lookY = 2.0 + grow * 22.0;
    s.camera({-2.0, camY, camZ}, {2.0, lookY, 0}, 32);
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
    s.ball({}, {0, 0, -95}, {55, 38, 24}, 0x74889a);
    if (s.empty) return;
    double ra = smooth(0.15, 0.30, u);
    if (ra > 0) {
        double ry = 6.0 + sin(t.seconds * 1.5) * 0.3;
        s.group = SECOND;
        s.ball({}, {-11, ry, 6}, {0.35, 0.35, 0.35}, 0xf2c14e);
        s.box({}, {-11, ry - 0.85, 6}, {0.7, 1.1, 0.45}, 0xd4a017);
        s.box({}, {-11, ry - 1.7, 6}, {0.95, 0.7, 0.6}, 0xb8860b);
    }
    s.group = LEAD;
    double w = H * 0.22;
    s.box({}, {tx, H * 0.52 + bob, 0}, {w, H * 0.62, w * 0.7}, 0x8a3324);
    s.ball({}, {tx - w * 0.1, H * 0.92 + bob, 0}, {H * 0.09, H * 0.10, H * 0.09}, 0xe8b88a);
    double swing = sin(t.seconds * 6.0) * H * 0.10 * (1.0 - grow * 0.5);
    s.box({}, {tx - w * 0.75, H * 0.55 + bob + swing, 0}, {w * 0.32, H * 0.5, w * 0.32}, 0xe8b88a);
    s.box({}, {tx + w * 0.75, H * 0.55 + bob - swing, 0}, {w * 0.32, H * 0.5, w * 0.32}, 0xe8b88a);
    s.box({}, {tx - w * 0.3, H * 0.16 + bob, 0}, {w * 0.36, H * 0.34, w * 0.36}, 0x3a3f4a);
    s.box({}, {tx + w * 0.3, H * 0.16 + bob, 0}, {w * 0.36, H * 0.34, w * 0.36}, 0x3a3f4a);
}
const Film film{24, {{"S1 transform charge", 240, stage}}};
