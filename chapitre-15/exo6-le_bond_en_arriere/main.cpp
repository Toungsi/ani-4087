#include <cstdio>
#include <iostream>

struct Recepteur {
    bool aApplique;
    long long dernierNumero;
    long long dernierePosition;
    long long bonds;
    long long reculMax;
};

static void applique(Recepteur& r, long long numero, long long position) {
    if (r.aApplique) {
        if (numero < r.dernierNumero) {
            ++r.bonds;
        }
        const long long recul = r.dernierePosition - position;
        if (recul > r.reculMax) {
            r.reculMax = recul;
        }
    }
    r.aApplique = true;
    r.dernierNumero = numero;
    r.dernierePosition = position;
}

int main() {
    long long n = 0;
    std::cin >> n;

    Recepteur sans = {false, 0, 0, 0, 0};
    Recepteur avec = {false, 0, 0, 0, 0};

    long long plusGrandRecu = 0;
    long long desordre = 0;
    long long jetes = 0;

    for (long long i = 1; i <= n; ++i) {
        long long numero = 0;
        long long x = 0;
        std::cin >> numero >> x;

        if (i > 1 && numero < plusGrandRecu) {
            ++desordre;
        }
        if (i == 1 || numero > plusGrandRecu) {
            plusGrandRecu = numero;
        }

        applique(sans, numero, x);

        if (!avec.aApplique || numero >= avec.dernierNumero) {
            applique(avec, numero, x);
            std::printf("%lld %lld SANS %lld AVEC %lld\n", i, numero, x, x);
        } else {
            ++jetes;
            std::printf("%lld %lld SANS %lld AVEC JETE\n", i, numero, x);
        }
    }

    std::printf("BONDS SANS %lld AVEC %lld\n", sans.bonds, avec.bonds);
    std::printf("RECUL_MAX SANS %lld AVEC %lld\n", sans.reculMax, avec.reculMax);
    std::printf("DESORDRE %lld SUR %lld\n", desordre, n);
    std::printf("JETES %lld\n", jetes);
    return 0;
}
