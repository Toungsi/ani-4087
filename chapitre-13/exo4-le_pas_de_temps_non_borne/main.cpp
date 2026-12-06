#include <iostream>

namespace {

long long ValeurAbsolue(long long valeur) {
    return valeur < 0 ? -valeur : valeur;
}

struct Bilan {
    long long distance = 0;
    long long saut = 0;
    long long image = 0;  // 0 : aucune image n'a produit de saut non nul.

    void Ajouter(long long deplacement, long long numero) {
        distance += deplacement;
        const long long amplitude = ValeurAbsolue(deplacement);
        if (amplitude > saut) {
            saut = amplitude;
            image = numero;
        }
    }
};

void Afficher(const char* nom, const Bilan& bilan) {
    std::cout << nom << " DISTANCE " << bilan.distance << " SAUT " << bilan.saut << " IMAGE ";
    if (bilan.saut == 0) {
        std::cout << "AUCUNE";
    } else {
        std::cout << bilan.image;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    long long vitesse = 0;
    long long borne = 0;
    long long remplacement = 0;
    long long t0 = 0;
    long long nbImages = 0;

    if (!(std::cin >> vitesse >> borne >> remplacement >> t0 >> nbImages)) {
        return 0;
    }

    if (nbImages <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    Bilan sansBorne;
    Bilan avecBorne;
    long long remplaces = 0;
    long long precedent = t0;

    for (long long i = 1; i <= nbImages; ++i) {
        long long t = 0;
        long long pousse = 0;
        std::cin >> t >> pousse;

        const long long pas = t - precedent;
        precedent = t;

        long long pasBorne = pas;
        if (pas < 0 || pas > borne) {
            pasBorne = remplacement;
            ++remplaces;
        }

        sansBorne.Ajouter(vitesse * pas * pousse, i);
        avecBorne.Ajouter(vitesse * pasBorne * pousse, i);
    }

    Afficher("SANS_BORNE", sansBorne);
    Afficher("AVEC_BORNE", avecBorne);
    std::cout << "REMPLACES " << remplaces << '\n';
    return 0;
}
