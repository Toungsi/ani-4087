#include <cstdio>
#include <iostream>

struct Vec {
    long long x;
    long long z;
};

static long long lacetNormalise(long long k) {
    return ((k % 4) + 4) % 4;
}

static Vec tourne(Vec decalage, long long quarts) {
    switch (lacetNormalise(quarts)) {
        case 0: return {decalage.x, decalage.z};
        case 1: return {decalage.z, -decalage.x};
        case 2: return {-decalage.x, -decalage.z};
        default: return {-decalage.z, decalage.x};
    }
}

static Vec avant(long long lacet) {
    switch (lacetNormalise(lacet)) {
        case 0: return {0, -1};
        case 1: return {-1, 0};
        case 2: return {0, 1};
        default: return {1, 0};
    }
}

static Vec droite(long long lacet) {
    switch (lacetNormalise(lacet)) {
        case 0: return {1, 0};
        case 1: return {0, -1};
        case 2: return {-1, 0};
        default: return {0, 1};
    }
}

static long long valeurAbsolue(long long v) {
    return v < 0 ? -v : v;
}

static bool estVu(Vec tete, long long lacetTete, Vec panneau) {
    const Vec v = {panneau.x - tete.x, panneau.z - tete.z};
    const Vec a = avant(lacetTete);
    const Vec d = droite(lacetTete);
    const long long f = v.x * a.x + v.z * a.z;
    const long long g = v.x * d.x + v.z * d.z;
    return f > 0 && valeurAbsolue(g) <= f;
}

int main() {
    Vec monde = {0, 0};
    Vec corps = {0, 0};
    Vec decalTete = {0, 0};
    Vec decalMain = {0, 0};
    std::cin >> monde.x >> monde.z >> corps.x >> corps.z
             >> decalTete.x >> decalTete.z >> decalMain.x >> decalMain.z;

    long long n = 0;
    std::cin >> n;

    long long vuMonde = 0;
    long long vuCorps = 0;
    long long vuMain = 0;
    long long vuTete = 0;

    for (long long t = 1; t <= n; ++t) {
        Vec tete = {0, 0};
        Vec main = {0, 0};
        long long lacetTete = 0;
        long long lacetMain = 0;
        std::cin >> tete.x >> tete.z >> lacetTete >> main.x >> main.z >> lacetMain;

        const Vec pCorps = {tete.x + corps.x, tete.z + corps.z};
        const Vec rotMain = tourne(decalMain, lacetMain);
        const Vec pMain = {main.x + rotMain.x, main.z + rotMain.z};
        const Vec rotTete = tourne(decalTete, lacetTete);
        const Vec pTete = {tete.x + rotTete.x, tete.z + rotTete.z};

        const bool b0 = estVu(tete, lacetTete, monde);
        const bool b1 = estVu(tete, lacetTete, pCorps);
        const bool b2 = estVu(tete, lacetTete, pMain);
        const bool b3 = estVu(tete, lacetTete, pTete);

        vuMonde += b0 ? 1 : 0;
        vuCorps += b1 ? 1 : 0;
        vuMain += b2 ? 1 : 0;
        vuTete += b3 ? 1 : 0;

        std::printf("%lld MONDE %lld %lld %s\n", t, monde.x, monde.z, b0 ? "VU" : "HORS");
        std::printf("%lld CORPS %lld %lld %s\n", t, pCorps.x, pCorps.z, b1 ? "VU" : "HORS");
        std::printf("%lld MAIN %lld %lld %s\n", t, pMain.x, pMain.z, b2 ? "VU" : "HORS");
        std::printf("%lld TETE %lld %lld %s\n", t, pTete.x, pTete.z, b3 ? "VU" : "HORS");
    }

    std::printf("VU MONDE %lld CORPS %lld MAIN %lld TETE %lld\n", vuMonde, vuCorps, vuMain, vuTete);
    return 0;
}
