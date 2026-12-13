#include <cstdio>
#include <iostream>

static long long pas(long long ecart) {
    long long p = ecart / 2;
    if (p == 0 && ecart != 0) {
        p = (ecart > 0) ? 1 : -1;
    }
    return p;
}

static long long valeurAbsolue(long long v) {
    return v < 0 ? -v : v;
}

int main() {
    long long a = 0;
    long long t = 0;
    long long k = 0;
    std::cin >> a >> t >> k;

    long long lacetM = 0;
    long long lacetT = 0;
    long long ecartM = a;
    long long ecartT = a;

    long long luM = -1;
    long long luT = -1;

    for (long long essai = 0; essai <= k; ++essai) {
        if (essai > 0) {
            lacetM += pas(ecartM);
            lacetT += pas(ecartT);
            ecartM = a - lacetM;
            ecartT = a;
        }

        if (luM < 0 && valeurAbsolue(ecartM) <= t) {
            luM = essai;
        }
        if (luT < 0 && valeurAbsolue(ecartT) <= t) {
            luT = essai;
        }

        std::printf("%lld %lld %lld %lld %lld\n", essai, lacetM, ecartM, lacetT, ecartT);
    }

    if (luM >= 0) {
        std::printf("MONDE LU %lld\n", luM);
    } else {
        std::printf("MONDE JAMAIS\n");
    }
    if (luT >= 0) {
        std::printf("TETE LU %lld\n", luT);
    } else {
        std::printf("TETE JAMAIS\n");
    }
    return 0;
}
