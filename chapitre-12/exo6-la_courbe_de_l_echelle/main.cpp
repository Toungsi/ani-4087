#include <iostream>
#include <string>

namespace {

const long long kEchelleMin = 20;
const long long kEchelleMax = 200;
const long long kPlancher = 64;

long long Plancher(long long valeur) {
    return valeur < kPlancher ? kPlancher : valeur;
}

}  // namespace

int main() {
    std::string mode;
    long long premier = 0;
    long long hauteur = 0;
    long long fixe = 0;
    long long parMillion = 0;
    long long budget = 0;
    long long nbEchelles = 0;

    if (!(std::cin >> mode >> premier >> hauteur >> fixe >> parMillion >> budget >> nbEchelles)) {
        return 0;
    }

    // CASQUE : la taille recommandee. SIM : une moitie de fenetre par oeil.
    const long long largeur = (mode == "SIM") ? premier / 2 : premier;
    std::cout << "RECOMMANDE " << largeur << ' ' << hauteur << '\n';

    bool trouve = false;
    long long meilleure = 0;

    for (long long i = 0; i < nbEchelles; ++i) {
        long long echelle = 0;
        std::cin >> echelle;

        if (echelle < kEchelleMin) {
            echelle = kEchelleMin;
        } else if (echelle > kEchelleMax) {
            echelle = kEchelleMax;
        }

        const long long w = Plancher(largeur * echelle / 100);
        const long long h = Plancher(hauteur * echelle / 100);
        const long long pixels = w * h;

        // Division tronquee faite a la fin du calcul.
        const long long gpu = fixe + parMillion * pixels / 1000000;
        const bool tient = gpu <= budget;

        if (tient && (!trouve || echelle > meilleure)) {
            trouve = true;
            meilleure = echelle;
        }

        std::cout << echelle << ' ' << w << ' ' << h << ' ' << pixels << ' ' << gpu << ' '
                  << (tient ? "OK" : "TROP") << '\n';
    }

    if (trouve) {
        std::cout << "MEILLEURE " << meilleure << '\n';
    } else {
        std::cout << "MEILLEURE AUCUNE\n";
    }
    return 0;
}
