#include <iostream>

namespace {

// Nombre d'images pour parcourir toute la fermeture, arrondi a l'entier superieur.
long long NombreImages(long long fermeture, long long pas) {
    return (fermeture + pas - 1) / pas;
}

void AfficherPhase(const char* nom, long long fermeture, long long pas, long long hz) {
    const long long images = NombreImages(fermeture, pas);
    std::cout << nom << ' ' << images << " IMAGES " << (images * 1000 / hz) << " MS\n";
}

}  // namespace

int main() {
    long long vmax = 0;
    long long fermetureMax = 0;
    long long gain = 0;
    long long perte = 0;
    long long hz = 0;
    long long nbImages = 0;

    if (!(std::cin >> vmax >> fermetureMax >> gain >> perte >> hz >> nbImages)) {
        return 0;
    }

    long long courante = 0;
    long long maximum = 0;
    long long assombries = 0;

    for (long long i = 1; i <= nbImages; ++i) {
        long long vitesse = 0;
        std::cin >> vitesse;

        if (vitesse > vmax) {
            vitesse = vmax;
        }
        const long long cible = vmax > 0 ? fermetureMax * vitesse / vmax : 0;

        if (cible > courante) {
            courante += gain;
            if (courante > cible) {
                courante = cible;
            }
        } else if (cible < courante) {
            courante -= perte;
            if (courante < cible) {
                courante = cible;
            }
        }

        if (courante > maximum) {
            maximum = courante;
        }
        if (courante > 0) {
            ++assombries;
        }

        std::cout << i << ' ' << cible << ' ' << courante << '\n';
    }

    AfficherPhase("FERMETURE", fermetureMax, gain, hz);
    AfficherPhase("OUVERTURE", fermetureMax, perte, hz);
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << '\n';
    return 0;
}
