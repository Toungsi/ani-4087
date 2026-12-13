#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const double pi = std::acos(-1.0);

    long long hx = 0;
    long long hy = 0;
    long long hz = 0;
    long long sx = 0;
    long long sy = 0;
    long long sz = 0;
    std::cin >> hx >> hy >> hz >> sx >> sy >> sz;

    std::string mode;
    long long n = 0;
    std::cin >> mode >> n;

    std::vector<long long> lacets(static_cast<size_t>(n > 0 ? n : 0));
    for (long long i = 0; i < n; ++i) {
        std::cin >> lacets[static_cast<size_t>(i)];
    }

    const double vx = static_cast<double>(sx - hx) / 100.0;
    const double vy = static_cast<double>(sy - hy) / 100.0;
    const double vz = static_cast<double>(sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool memePosition = (sx == hx && sy == hy && sz == hz);
    const double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    std::vector<long long> gainsG;
    std::vector<long long> gainsD;
    long long differentes = 0;

    for (long long i = 0; i < n; ++i) {
        const long long lu = lacets[static_cast<size_t>(i)];
        const long long utilise = (mode == "FIGEE") ? lacets[0] : lu;

        double g = 1.0;
        double d = 1.0;
        if (!memePosition) {
            const double rad = static_cast<double>(utilise) * pi / 180.0;
            const double c = (vx * std::cos(rad) - vz * std::sin(rad)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (d > 1.3 * g) {
            cote = "DROITE";
        } else if (g > 1.3 * d) {
            cote = "GAUCHE";
        }

        const long long gm = std::llround(g * 1000.0);
        const long long dm = std::llround(d * 1000.0);

        bool dejaVu = false;
        for (size_t j = 0; j < gainsG.size(); ++j) {
            if (gainsG[j] == gm && gainsD[j] == dm) {
                dejaVu = true;
                break;
            }
        }
        if (!dejaVu) {
            gainsG.push_back(gm);
            gainsD.push_back(dm);
            ++differentes;
        }

        std::printf("%lld %.3f %.3f %s\n", lu, g, d, cote);
    }

    std::printf("DIFFERENTES %lld\n", differentes);
    return 0;
}
