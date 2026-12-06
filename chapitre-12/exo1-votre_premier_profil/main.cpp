#include <algorithm>
#include <iostream>
#include <vector>

namespace {

const int kNbCompteurs = 5;

}  // namespace

int main() {
    long long nbImages = 0;
    if (!(std::cin >> nbImages)) {
        return 0;
    }

    if (nbImages <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    // Une colonne par compteur : g, c, o, e, l. Chacune se trie a part.
    std::vector<std::vector<long long>> colonnes(kNbCompteurs);
    for (long long i = 0; i < nbImages; ++i) {
        for (int k = 0; k < kNbCompteurs; ++k) {
            long long valeur = 0;
            std::cin >> valeur;
            colonnes[static_cast<size_t>(k)].push_back(valeur);
        }
    }

    const char* noms[kNbCompteurs] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    long long medianes[kNbCompteurs] = {0, 0, 0, 0, 0};

    for (int k = 0; k < kNbCompteurs; ++k) {
        std::vector<long long>& colonne = colonnes[static_cast<size_t>(k)];
        std::sort(colonne.begin(), colonne.end());

        // Place (N - 1) / 2, comptee depuis 0 : la plus petite des deux valeurs du milieu si N est pair.
        const long long mediane = colonne[static_cast<size_t>((nbImages - 1) / 2)];
        const long long maximum = colonne.back();
        medianes[k] = mediane;

        std::cout << noms[k] << " MEDIANE " << mediane << " MAX " << maximum << '\n';
    }

    if (medianes[0] > medianes[1]) {
        std::cout << "LIMITE CARTE\n";
    } else if (medianes[1] > medianes[0]) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }
    return 0;
}
