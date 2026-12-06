#include <iostream>
#include <string>
#include <vector>

namespace {

struct Poste {
    std::string nom;
    long long coutPoste;
};

}  // namespace

int main() {
    long long tout = 0;
    long long nbPostes = 0;
    if (!(std::cin >> tout >> nbPostes)) {
        return 0;
    }

    std::vector<Poste> postes;
    long long somme = 0;
    for (long long i = 0; i < nbPostes; ++i) {
        std::string nom;
        long long coupe = 0;
        std::cin >> nom >> coupe;

        // Le cout d'un poste : ce que l'on gagne en le coupant seul. Il peut etre negatif.
        const long long coutPoste = tout - coupe;
        postes.push_back({nom, coutPoste});
        somme += coutPoste;
    }

    // Tri par insertion, stable : a cout egal, l'ordre de l'entree est garde.
    for (size_t i = 1; i < postes.size(); ++i) {
        const Poste courant = postes[i];
        size_t j = i;
        while (j > 0 && postes[j - 1].coutPoste < courant.coutPoste) {
            postes[j] = postes[j - 1];
            --j;
        }
        postes[j] = courant;
    }

    for (size_t i = 0; i < postes.size(); ++i) {
        std::cout << (i + 1) << ' ' << postes[i].nom << ' ' << postes[i].coutPoste << '\n';
    }

    std::cout << "TOTAL " << somme << '\n';
    std::cout << "RESTE " << (tout - somme) << '\n';
    return 0;
}
