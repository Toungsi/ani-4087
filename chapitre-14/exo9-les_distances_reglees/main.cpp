#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

static double borne01(double g) {
    if (g < 0.0) {
        return 0.0;
    }
    if (g > 1.0) {
        return 1.0;
    }
    return g;
}

static double gain(const std::string& modele, double mini, double maxi, double c, double dist) {
    if (modele == "INVERSE") {
        if (dist < mini) {
            return 1.0;
        }
        if (dist > maxi) {
            return 0.0;
        }
        return mini / (mini + c * (dist - mini));
    }
    if (modele == "LINEAIRE") {
        return borne01(1.0 - c * (dist - mini) / (maxi - mini));
    }
    if (modele == "EXPONENTIEL") {
        if (dist < mini) {
            return 1.0;
        }
        return borne01(std::pow(dist / mini, -c));
    }
    return 1.0;
}

int main() {
    long long k = 0;
    std::cin >> k;

    std::vector<std::string> modeles(static_cast<size_t>(k));
    std::vector<long long> mins(static_cast<size_t>(k));
    std::vector<long long> maxs(static_cast<size_t>(k));
    std::vector<long long> chutes(static_cast<size_t>(k));
    for (long long i = 0; i < k; ++i) {
        const size_t s = static_cast<size_t>(i);
        std::cin >> modeles[s] >> mins[s] >> maxs[s] >> chutes[s];
    }

    long long n = 0;
    std::cin >> n;
    std::vector<long long> distances(static_cast<size_t>(n > 0 ? n : 0));
    for (long long j = 0; j < n; ++j) {
        std::cin >> distances[static_cast<size_t>(j)];
    }

    for (long long i = 0; i < k; ++i) {
        const size_t s = static_cast<size_t>(i);
        const double c = static_cast<double>(chutes[s]) / 100.0;

        long long plusPetit = 0;
        long long plusGrand = 0;
        for (long long j = 0; j < n; ++j) {
            const long long d = distances[static_cast<size_t>(j)];
            const double g = gain(modeles[s], static_cast<double>(mins[s]), static_cast<double>(maxs[s]), c, static_cast<double>(d));
            const long long milliemes = std::llround(g * 1000.0);

            if (j == 0 || milliemes < plusPetit) {
                plusPetit = milliemes;
            }
            if (j == 0 || milliemes > plusGrand) {
                plusGrand = milliemes;
            }
            std::printf("%lld %lld %lld.%03lld\n", i + 1, d, milliemes / 1000, milliemes % 1000);
        }

        const long long ecart = (n > 0) ? plusGrand - plusPetit : 0;
        std::printf("%lld ECART %lld.%03lld\n", i + 1, ecart / 1000, ecart % 1000);
    }
    return 0;
}
