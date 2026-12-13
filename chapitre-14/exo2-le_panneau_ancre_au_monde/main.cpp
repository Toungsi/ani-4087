#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double pi = std::acos(-1.0);
    const double radVersDeg = 180.0 / pi;
    const double degVersRad = pi / 180.0;

    long long largeur = 0;
    long long champ = 1;
    std::cin >> largeur >> champ;

    long long px = 0;
    long long pz = 0;
    long long nx = 0;
    long long nz = 0;
    long long h = 0;
    std::cin >> px >> pz >> nx >> nz >> h;

    long long total = 0;
    std::cin >> total;

    const double densite = static_cast<double>(largeur) / static_cast<double>(champ);
    const double angleMin = 20.0 / densite;

    long long lisibles = 0;
    bool retenue = false;
    double distanceMax = 0.0;

    for (long long i = 1; i <= total; ++i) {
        long long x = 0;
        long long z = 0;
        std::cin >> x >> z;

        const long long vx = x - px;
        const long long vz = z - pz;

        if (vx * nx + vz * nz <= 0) {
            std::printf("%lld DOS\n", i);
            continue;
        }

        const long long carre = vx * vx + vz * vz;
        if (carre < 250000) {
            std::printf("%lld %lld TROP_PRES\n", i, static_cast<long long>(std::llround(std::sqrt(static_cast<double>(carre)))));
            continue;
        }

        const double d = std::sqrt(static_cast<double>(carre));
        const double angle = 2.0 * std::atan(static_cast<double>(h) / (2.0 * d)) * radVersDeg;
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";
        if (pixels < 12.0) {
            verdict = "ILLISIBLE";
        } else if (pixels < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        if (!retenue || d > distanceMax) {
            distanceMax = d;
            retenue = true;
        }

        std::printf("%lld %lld %.1f %s\n", i, static_cast<long long>(std::llround(d)), pixels, verdict);
    }

    std::printf("LISIBLE %lld SUR %lld\n", lisibles, total);

    if (retenue) {
        const double minimale = 2.0 * distanceMax * std::tan(angleMin * degVersRad / 2.0);
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(minimale)));
    } else {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    }
    return 0;
}
