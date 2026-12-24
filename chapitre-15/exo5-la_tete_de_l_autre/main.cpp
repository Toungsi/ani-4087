#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

struct Vec {
    double x;
    double y;
    double z;
};

struct Quat {
    double x;
    double y;
    double z;
    double w;
};

static Vec produitVectoriel(Vec p, Vec q) {
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

static Vec tourne(Quat q, Vec v) {
    const Vec u = {q.x, q.y, q.z};
    const Vec c1 = produitVectoriel(u, v);
    const Vec c2 = produitVectoriel(u, c1);
    return {v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
            v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
            v.z + 2.0 * q.w * c1.z + 2.0 * c2.z};
}

static long long milliemes(double v) {
    return std::llround(v * 1000.0);
}

int main() {
    const double pi = std::acos(-1.0);

    std::string ordre;
    long long n = 0;
    std::cin >> ordre >> n;

    long long erreurs = 0;
    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        long long b = 0;
        std::cin >> a >> b;

        const double ha = static_cast<double>(a) * pi / 180.0 / 2.0;
        const double hb = static_cast<double>(b) * pi / 180.0 / 2.0;

        const double nombres[4] = {
            std::cos(ha) * std::sin(hb),
            std::sin(ha) * std::cos(hb),
            -std::sin(ha) * std::sin(hb),
            std::cos(ha) * std::cos(hb)};

        const Quat envoye = {nombres[0], nombres[1], nombres[2], nombres[3]};
        Quat recu = envoye;
        if (ordre == "WXYZ") {
            recu = {nombres[1], nombres[2], nombres[3], nombres[0]};
        }

        const Vec repos = {0.0, 0.0, -1.0};
        const Vec haut = {0.0, 1.0, 0.0};

        const Vec av1 = tourne(envoye, repos);
        const Vec hu1 = tourne(envoye, haut);
        const Vec av2 = tourne(recu, repos);
        const Vec hu2 = tourne(recu, haut);

        const long long e[6] = {milliemes(av1.x), milliemes(av1.y), milliemes(av1.z),
                                milliemes(hu1.x), milliemes(hu1.y), milliemes(hu1.z)};
        const long long r[6] = {milliemes(av2.x), milliemes(av2.y), milliemes(av2.z),
                                milliemes(hu2.x), milliemes(hu2.y), milliemes(hu2.z)};

        const bool avantEgal = e[0] == r[0] && e[1] == r[1] && e[2] == r[2];
        const bool hautEgal = e[3] == r[3] && e[4] == r[4] && e[5] == r[5];

        const char* verdict = "JUSTE";
        if (!avantEgal) {
            verdict = "FAUX";
        } else if (!hautEgal) {
            verdict = "RENVERSE";
        }
        if (!(avantEgal && hautEgal)) {
            ++erreurs;
        }

        std::printf("%lld ENVOYE %lld %lld %lld %lld %lld %lld\n", i, e[0], e[1], e[2], e[3], e[4], e[5]);
        std::printf("%lld RECU %lld %lld %lld %lld %lld %lld %s\n", i, r[0], r[1], r[2], r[3], r[4], r[5], verdict);
    }

    std::printf("ERREURS %lld SUR %lld\n", erreurs, n);
    return 0;
}
