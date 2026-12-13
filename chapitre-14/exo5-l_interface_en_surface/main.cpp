#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    long long cx = 0;
    long long cy = 0;
    long long zp = 0;
    long long largeur = 1;
    long long hauteur = 1;
    std::cin >> cx >> cy >> zp >> largeur >> hauteur;

    long long px = 1;
    long long py = 1;
    std::cin >> px >> py;

    long long total = 0;
    std::cin >> total;

    const double w = static_cast<double>(largeur);
    const double h = static_cast<double>(hauteur);
    const double gauche = static_cast<double>(cx) - w / 2.0;
    const double haut = static_cast<double>(cy) + h / 2.0;

    long long touches = 0;
    for (long long i = 1; i <= total; ++i) {
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        if (oz <= zp) {
            std::printf("%lld DOS\n", i);
            continue;
        }
        if (dz == 0) {
            std::printf("%lld PARALLELE\n", i);
            continue;
        }
        if (dz > 0) {
            std::printf("%lld OPPOSE\n", i);
            continue;
        }

        const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        const double x = static_cast<double>(ox) + t * static_cast<double>(dx);
        const double y = static_cast<double>(oy) + t * static_cast<double>(dy);

        const double u = (x - gauche) / w;
        const double v = (haut - y) / h;

        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::printf("%lld HORS\n", i);
            continue;
        }

        const long long col = static_cast<long long>(std::floor(u * static_cast<double>(px)));
        const long long lig = static_cast<long long>(std::floor(v * static_cast<double>(py)));
        std::printf("%lld PIXEL %lld %lld\n", i, col, lig);
        ++touches;
    }

    std::printf("TOUCHES %lld SUR %lld\n", touches, total);
    return 0;
}
