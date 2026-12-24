#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    unsigned long long moi = 0;
    long long total = 0;
    std::cin >> moi >> total;

    long long affiches = 0;
    long long soi = 0;
    long long invalides = 0;

    for (long long i = 1; i <= total; ++i) {
        long long n = 0;
        std::cin >> n;

        std::vector<unsigned long long> octets;
        for (long long j = 0; j < n; ++j) {
            std::string mot;
            std::cin >> mot;
            octets.push_back(std::stoull(mot, nullptr, 16));
        }

        if (n != 8) {
            ++invalides;
            std::printf("%lld INVALIDE\n", i);
            continue;
        }

        unsigned long long identifiant = 0;
        unsigned long long compteur = 0;
        for (size_t j = 0; j < 4; ++j) {
            identifiant = identifiant * 256ULL + octets[j];
            compteur = compteur * 256ULL + octets[j + 4];
        }

        if (identifiant == moi) {
            ++soi;
            std::printf("%lld SOI\n", i);
        } else {
            ++affiches;
            std::printf("%lld %llu %llu\n", i, identifiant, compteur);
        }
    }

    std::printf("RECUS %lld SOI %lld INVALIDES %lld\n", affiches, soi, invalides);
    return 0;
}
