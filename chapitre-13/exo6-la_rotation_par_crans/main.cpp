#include <iostream>

namespace {

long long ValeurAbsolue(long long valeur) {
    return valeur < 0 ? -valeur : valeur;
}

}  // namespace

int main() {
    long long seuil = 0;
    long long cran = 0;
    long long nbImages = 0;

    if (!(std::cin >> seuil >> cran >> nbImages)) {
        return 0;
    }

    if (nbImages <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;
    long long cumul = 0;
    long long nbCrans = 0;
    long long sansArmement = 0;

    for (long long i = 1; i <= nbImages; ++i) {
        long long axe = 0;
        std::cin >> axe;

        const long long amplitude = ValeurAbsolue(axe);
        long long pivot = 0;

        if (amplitude > seuil) {
            ++sansArmement;
        }

        if (!arme && amplitude > seuil) {
            pivot = axe > 0 ? cran : -cran;
            arme = true;
        } else if (arme && 2 * amplitude < seuil) {
            // Il faut relacher sous la moitie du seuil pour recommencer.
            arme = false;
        }

        if (pivot != 0) {
            ++nbCrans;
        }
        cumul += pivot;

        const long long lacet = ((cumul % 360) + 360) % 360;
        std::cout << i << ' ' << pivot << ' ' << lacet << '\n';
    }

    std::cout << "CRANS " << nbCrans << " SANS_ARMEMENT " << sansArmement << '\n';
    return 0;
}
