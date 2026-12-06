#include <iostream>
#include <string>
#include <vector>

namespace {

struct Groupe {
    std::string maillage;
    std::string materiau;
    long long nombre;
};

}  // namespace

int main() {
    long long yeux = 0;
    long long maxInstances = 0;
    long long coutOrdre = 0;
    long long nbObjets = 0;

    if (!(std::cin >> yeux >> maxInstances >> coutOrdre >> nbObjets)) {
        return 0;
    }

    // Les groupes gardent l'ordre d'apparition de leur premier objet.
    std::vector<Groupe> groupes;
    for (long long i = 0; i < nbObjets; ++i) {
        std::string maillage;
        std::string materiau;
        std::cin >> maillage >> materiau;

        bool trouve = false;
        for (Groupe& g : groupes) {
            if (g.maillage == maillage && g.materiau == materiau) {
                ++g.nombre;
                trouve = true;
                break;
            }
        }
        if (!trouve) {
            groupes.push_back({maillage, materiau, 1});
        }
    }

    long long sommePaquets = 0;
    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    }
    for (const Groupe& g : groupes) {
        // Nombre de paquets d'au plus M instances, arrondi a l'entier superieur.
        const long long paquets = (g.nombre + maxInstances - 1) / maxInstances;
        sommePaquets += paquets;
        std::cout << "GROUPE " << g.maillage << ' ' << g.materiau << ' ' << g.nombre << " ORDRES "
                  << paquets << '\n';
    }

    const long long ordresUnParUn = yeux * nbObjets;
    const long long ordresInstancie = yeux * sommePaquets;
    const long long cpuUnParUn = ordresUnParUn * coutOrdre;
    const long long cpuInstancie = ordresInstancie * coutOrdre;

    std::cout << "UN_PAR_UN " << ordresUnParUn << " CPU " << cpuUnParUn << '\n';
    std::cout << "INSTANCIE " << ordresInstancie << " CPU " << cpuInstancie << '\n';
    std::cout << "GAIN " << (cpuUnParUn - cpuInstancie) << '\n';
    return 0;
}
