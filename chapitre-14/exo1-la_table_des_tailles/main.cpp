#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    const double pi = std::acos(-1.0);
    const double radVersDeg = 180.0 / pi;
    const double degVersRad = pi / 180.0;

    long long largeur = 0;
    long long champ = 1;
    long long n = 0;
    std::cin >> largeur >> champ >> n;

    const double densite = static_cast<double>(largeur) / static_cast<double>(champ);
    const double angleMin = 20.0 / densite;

    long long lisibles = 0;
    for (long long i = 0; i < n; ++i) {
        long long h = 0;
        long long d = 0;
        std::cin >> h >> d;

        const double angle = 2.0 * std::atan(static_cast<double>(h) / (2.0 * static_cast<double>(d))) * radVersDeg;
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";
        if (pixels < 12.0) {
            verdict = "ILLISIBLE";
        } else if (pixels < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        const double minimale = 2.0 * static_cast<double>(d) * std::tan(angleMin * degVersRad / 2.0);
        const long long m = static_cast<long long>(std::ceil(minimale));

        std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict, m);
    }

    std::printf("LISIBLES %lld SUR %lld\n", lisibles, n);
    return 0;
}
