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
    long long zoneMorte = 0;
    long long nbImages = 0;

    if (!(std::cin >> vitesse >> zoneMorte >> nbImages)) {
        return 0;
    }

    if (nbImages <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double decalageX = 0.0;
    double decalageZ = 0.0;
    double distance = 0.0;

    for (long long i = 1; i <= nbImages; ++i) {
        long long lacet = 0;
        long long tangage = 0;
        long long sx = 0;
        long long sy = 0;
        long long dt = 0;
        std::cin >> lacet >> tangage >> sx >> sy >> dt;

        const char* etat = "MARCHE";

        if (sx * sx + sy * sy < zoneMorte * zoneMorte) {
            etat = "ZONE_MORTE";
        } else {
            const double lac = EnRadians(static_cast<double>(lacet));
            const double tang = EnRadians(static_cast<double>(tangage));

            // Avant du regard, composante verticale laissee de cote (aplatissement).
            double fx = -std::sin(lac) * std::cos(tang);
            double fz = -std::cos(lac) * std::cos(tang);
            const double longueur = std::sqrt(fx * fx + fz * fz);

            if (longueur <= kEpsilonAvant) {
                etat = "VERTICAL";
            } else {
                // Renormalisation, puis droite calculee dans le plan du sol.
                fx /= longueur;
                fz /= longueur;
                const double rx = -fz;
                const double rz = fx;

                const double a = std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                const double m = static_cast<double>(zoneMorte) / 1000.0;
                const double u = (a - m) / (1.0 - m);
                const double d = static_cast<double>(vitesse) * u * static_cast<double>(dt) / 1000.0;

                double px = 0.0;
                double pz = 0.0;
                if (a > 0.0) {
                    const double nx = static_cast<double>(sx) / (1000.0 * a);
                    const double ny = static_cast<double>(sy) / (1000.0 * a);
                    px = (fx * ny + rx * nx) * d;
                    pz = (fz * ny + rz * nx) * d;
                }

                decalageX += px;
                decalageZ += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }

        std::cout << i << ' ' << std::llround(decalageX) << ' ' << std::llround(decalageZ)
                  << ' ' << etat << '\n';
    }

    std::cout << "DISTANCE " << std::llround(distance) << '\n';
    return 0;
}
