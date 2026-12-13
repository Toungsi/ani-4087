#include <cmath>
#include <cstdio>
#include <iostream>

static long long racineEntiere(long long n) {
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r * r > n) {
        --r;
    }
    while ((r + 1) * (r + 1) <= n) {
        ++r;
    }
    return r;
}

static long long valeurAbsolue(long long v) {
    return v < 0 ? -v : v;
}

struct Entendu {
    long long dist;
    const char* cote;
};

static Entendu ecoute(long long ax, long long az, long long sx, long long sz, long long k) {
    const long long vx = sx - ax;
    const long long vz = sz - az;
    const long long dist = racineEntiere(vx * vx + vz * vz);

    long long dx = 1;
    long long dz = 0;
    switch (((k % 4) + 4) % 4) {
        case 0: dx = 1; dz = 0; break;
        case 1: dx = 0; dz = -1; break;
        case 2: dx = -1; dz = 0; break;
        default: dx = 0; dz = 1; break;
    }

    const long long r = vx * dx + vz * dz;
    const char* cote = "AXE";
    if (r > 0) {
        cote = "DROITE";
    } else if (r < 0) {
        cote = "GAUCHE";
    }
    return {dist, cote};
}

int main() {
    long long sx = 0;
    long long sz = 0;
    long long n = 0;
    std::cin >> sx >> sz >> n;

    long long decalageX = 0;
    long long decalageZ = 0;
    long long ecartMax = 0;

    for (long long t = 1; t <= n; ++t) {
        long long hx = 0;
        long long hz = 0;
        long long k = 0;
        long long mx = 0;
        long long mz = 0;
        std::cin >> hx >> hz >> k >> mx >> mz;

        decalageX += mx;
        decalageZ += mz;

        const Entendu avec = ecoute(hx + decalageX, hz + decalageZ, sx, sz, k);
        const Entendu sans = ecoute(hx, hz, sx, sz, k);

        const long long ecart = valeurAbsolue(avec.dist - sans.dist);
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }

        std::printf("%lld AVEC %lld %s SANS %lld %s\n", t, avec.dist, avec.cote, sans.dist, sans.cote);
    }

    std::printf("ECART_MAX %lld\n", ecartMax);
    return 0;
}
