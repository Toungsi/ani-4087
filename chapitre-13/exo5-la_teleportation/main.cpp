#include <iostream>

int main() {
    long long demiSalle = 0;
    long long posX = 0;
    long long posZ = 0;
    long long nbImages = 0;

    if (!(std::cin >> demiSalle >> posX >> posZ >> nbImages)) {
        return 0;
    }

    bool tenue = false;        // La gachette etait-elle tenue a l'image precedente ?
    bool pointValide = false;  // Le dernier point vise est-il valide ?
    long long pointX = 0;
    long long pointZ = 0;
    long long nbSauts = 0;

    for (long long i = 1; i <= nbImages; ++i) {
        long long g = 0;
        long long ox = 0;
        long long oy = 0;
        long long oz = 0;
        long long dx = 0;
        long long dy = 0;
        long long dz = 0;
        std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

        if (g == 1) {
            pointValide = false;

            if (dy < 0) {
                // Une seule division, a la fin, tronquee vers zero.
                const long long diviseur = -dy;
                const long long x = (ox * diviseur + dx * oy) / diviseur;
                const long long z = (oz * diviseur + dz * oy) / diviseur;

                if (x >= -demiSalle && x <= demiSalle && z >= -demiSalle && z <= demiSalle) {
                    pointValide = true;
                    pointX = x;
                    pointZ = z;
                }
            }

            if (pointValide) {
                std::cout << i << " VISE " << pointX << ' ' << pointZ << '\n';
            } else {
                std::cout << i << " VISE HORS\n";
            }
            tenue = true;
        } else {
            if (tenue) {
                if (pointValide) {
                    posX = pointX;
                    posZ = pointZ;
                    ++nbSauts;
                    std::cout << i << " SAUT " << posX << ' ' << posZ << '\n';
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
        }
    }

    std::cout << "POSITION " << posX << ' ' << posZ << '\n';
    std::cout << "SAUTS " << nbSauts << '\n';
    return 0;
}
