#include <algorithm>
#include <cstdio>
#include <iostream>
#include <vector>

int main() {
    long long intervalle = 0;
    long long borne = 0;
    long long n = 0;
    std::cin >> intervalle >> borne >> n;

    std::vector<long long> numeros(static_cast<size_t>(n > 0 ? n : 0));
    for (long long i = 0; i < n; ++i) {
        std::cin >> numeros[static_cast<size_t>(i)];
    }

    std::sort(numeros.begin(), numeros.end());
    numeros.erase(std::unique(numeros.begin(), numeros.end()), numeros.end());

    const long long recus = static_cast<long long>(numeros.size());
    const long long doublons = n - recus;

    long long attendus = 0;
    long long perdus = 0;
    long long centiemes = 0;
    long long rafale = 0;
    long long silence = 0;

    if (n > 0) {
        attendus = numeros.back() - numeros.front() + 1;
        perdus = attendus - recus;
        centiemes = (perdus * 20000 + attendus) / (2 * attendus);
        for (size_t i = 1; i < numeros.size(); ++i) {
            const long long trou = numeros[i] - numeros[i - 1] - 1;
            if (trou > rafale) {
                rafale = trou;
            }
        }
        silence = (rafale + 1) * intervalle;
    }

    std::printf("RECUS %lld\n", recus);
    std::printf("DOUBLONS %lld\n", doublons);
    std::printf("ATTENDUS %lld\n", attendus);
    std::printf("PERDUS %lld\n", perdus);
    std::printf("TAUX %lld.%02lld\n", centiemes / 100, centiemes % 100);
    std::printf("RAFALE %lld\n", rafale);
    std::printf("SILENCE %lld\n", silence);
    std::printf("VERDICT %s\n", silence > borne ? "FIGE" : "FLUIDE");
    return 0;
}
