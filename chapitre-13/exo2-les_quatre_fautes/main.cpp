#include <cmath>
#include <iostream>

namespace {

const double kPi = 3.14159265358979323846;
const double kEpsilonAvant = 0.0001;

double EnRadians(double degres) {
    return degres * kPi / 180.0;
}

}  // namespace

int main() {
    long long vitesse = 0;
    long long nbPoses = 0;

    if (!(std::cin >> vitesse >> nbPoses)) {
        return 0;
    }

    if (nbPoses <= 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    long long totalPlonge = 0;
    long long totalMonte = 0;
    long long totalLent = 0;
    long long totalRoule = 0;
    long long totalGarde = 0;

    for (long long i = 1; i <= nbPoses; ++i) {
        long long lacetDeg = 0;
        long long tangageDeg = 0;
        long long roulisDeg = 0;
        std::cin >> lacetDeg >> tangageDeg >> roulisDeg;

        const double lacet = EnRadians(static_cast<double>(lacetDeg));
        const double tangage = EnRadians(static_cast<double>(tangageDeg));
        const double roulis = EnRadians(static_cast<double>(roulisDeg));
        const double v = static_cast<double>(vitesse);

        const double fx = -std::cos(tangage) * std::sin(lacet);
        const double fy = std::sin(tangage);
        const double fz = -std::cos(tangage) * std::cos(lacet);
        const double ry = std::sin(roulis) * std::cos(tangage);

        const double horizontal = std::sqrt(fx * fx + fz * fz);

        // Le garde-fou se teste avant tout arrondi.
        const bool garde = horizontal <= kEpsilonAvant;

        const long long vy = std::llround(v * fy);
        const long long h = std::llround(v * horizontal);
        const long long ly = std::llround(v * ry);

        const bool plonge = vy < 0;
        const bool monte = vy > 0;
        const bool lent = h < vitesse;
        const bool roule = ly != 0;

        std::cout << i << ' ' << vy << ' ' << h << ' ' << ly;

        if (!plonge && !monte && !lent && !roule && !garde) {
            std::cout << " AUCUNE";
        } else {
            if (plonge) {
                std::cout << " PLONGE";
            }
            if (monte) {
                std::cout << " MONTE";
            }
            if (lent) {
                std::cout << " LENT";
            }
            if (roule) {
                std::cout << " ROULE";
            }
            if (garde) {
                std::cout << " GARDE";
            }
        }
        std::cout << '\n';

        totalPlonge += plonge ? 1 : 0;
        totalMonte += monte ? 1 : 0;
        totalLent += lent ? 1 : 0;
        totalRoule += roule ? 1 : 0;
        totalGarde += garde ? 1 : 0;
    }

    std::cout << "PLONGE " << totalPlonge << " MONTE " << totalMonte << " LENT " << totalLent
              << " ROULE " << totalRoule << " GARDE " << totalGarde << '\n';
    return 0;
}
