#include <cstdio>
#include <iostream>

int main() {
    long long n = 0;
    std::cin >> n;

    long long incomplets = 0;
    for (long long i = 1; i <= n; ++i) {
        long long fx = 0, fy = 0, fz = 0;
        long long ux = 0, uy = 0, uz = 0;
        long long sx = 0, sy = 0, sz = 0;
        std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz;

        const long long rx = fy * uz - fz * uy;
        const long long ry = fz * ux - fx * uz;
        const long long rz = fx * uy - fy * ux;

        const bool droiteNulle = (rx == 0 && ry == 0 && rz == 0);
        const bool hautNul = (ux == 0 && uy == 0 && uz == 0);

        const char* cote = "MILIEU";
        if (droiteNulle) {
            cote = "SANS_DROITE";
        } else {
            const long long r = sx * rx + sy * ry + sz * rz;
            if (r > 0) {
                cote = "DROITE";
            } else if (r < 0) {
                cote = "GAUCHE";
            }
        }

        const char* haut = "INCONNU";
        if (!hautNul) {
            const long long h = sx * ux + sy * uy + sz * uz;
            haut = (h > 0) ? "DESSUS" : (h < 0) ? "DESSOUS" : "NIVEAU";
        }

        const long long f = sx * fx + sy * fy + sz * fz;
        const char* avant = (f > 0) ? "DEVANT" : (f < 0) ? "DERRIERE" : "TRAVERS";

        if (droiteNulle || hautNul) {
            ++incomplets;
        }

        std::printf("%lld %s %s %s\n", i, cote, haut, avant);
    }

    std::printf("INCOMPLETS %lld SUR %lld\n", incomplets, n);
    return 0;
}
