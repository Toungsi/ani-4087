#include <iostream>
#include <string>
#include <vector>

namespace {

int IndexDe(const std::vector<std::string>& noms, const std::string& nom) {
    for (size_t i = 0; i < noms.size(); ++i) {
        if (noms[i] == nom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

}  // namespace

int main() {
    long long nbPersonnes = 0;
    long long nbConfigs = 0;
    if (!(std::cin >> nbPersonnes >> nbConfigs)) {
        return 0;
    }

    std::vector<std::string> configs(static_cast<size_t>(nbConfigs));
    for (std::string& nom : configs) {
        std::cin >> nom;
    }

    if (nbPersonnes <= 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    const size_t c = static_cast<size_t>(nbConfigs);
    std::vector<std::string> personnes;
    std::vector<std::vector<long long>> notes;       // notes[p][config dans l'ordre des noms]
    std::vector<std::vector<long long>> parPassage;  // parPassage[p][rang de passage]
    std::vector<std::vector<int>> classements;       // classements[p] : indices, du meilleur au moins bon

    for (long long p = 0; p < nbPersonnes; ++p) {
        std::string nom;
        std::cin >> nom;
        personnes.push_back(nom);

        std::vector<long long> notesPersonne(c, 0);
        std::vector<long long> passages(c, 0);
        for (size_t k = 0; k < c; ++k) {
            std::string config;
            long long note = 0;
            std::cin >> config >> note;
            const int index = IndexDe(configs, config);
            if (index >= 0) {
                notesPersonne[static_cast<size_t>(index)] = note;
            }
            passages[k] = note;
        }

        // Tri par note decroissante ; a note egale, l'ordre de la ligne des noms.
        std::vector<int> ordre;
        for (size_t i = 0; i < c; ++i) {
            ordre.push_back(static_cast<int>(i));
        }
        for (size_t i = 1; i < ordre.size(); ++i) {
            const int courant = ordre[i];
            size_t j = i;
            while (j > 0 && notesPersonne[static_cast<size_t>(ordre[j - 1])] <
                                notesPersonne[static_cast<size_t>(courant)]) {
                ordre[j] = ordre[j - 1];
                --j;
            }
            ordre[j] = courant;
        }

        notes.push_back(notesPersonne);
        parPassage.push_back(passages);
        classements.push_back(ordre);
    }

    const size_t nbP = personnes.size();

    for (size_t p = 0; p < nbP; ++p) {
        std::cout << personnes[p];
        for (int index : classements[p]) {
            std::cout << ' ' << configs[static_cast<size_t>(index)];
        }
        std::cout << '\n';
    }

    bool identiques = true;
    for (size_t p = 1; p < nbP; ++p) {
        if (classements[p] != classements[0]) {
            identiques = false;
        }
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << '\n';

    for (size_t i = 0; i < c; ++i) {
        long long somme = 0;
        for (size_t p = 0; p < nbP; ++p) {
            somme += notes[p][i];
        }
        std::cout << "MOYENNE " << configs[i] << ' ' << (somme * 10 / static_cast<long long>(nbP))
                  << '\n';
    }

    for (size_t k = 0; k < c; ++k) {
        long long somme = 0;
        for (size_t p = 0; p < nbP; ++p) {
            somme += parPassage[p][k];
        }
        std::cout << "PASSAGE " << (k + 1) << ' ' << (somme * 10 / static_cast<long long>(nbP)) << '\n';
    }

    // PREMIER_PARTOUT (rang 0) puis SECOND_PARTOUT (rang 1).
    const char* etiquettes[2] = {"PREMIER_PARTOUT", "SECOND_PARTOUT"};
    for (size_t rang = 0; rang < 2; ++rang) {
        bool partout = rang < c;
        for (size_t p = 1; partout && p < nbP; ++p) {
            if (classements[p][rang] != classements[0][rang]) {
                partout = false;
            }
        }
        std::cout << etiquettes[rang] << ' ';
        if (partout) {
            std::cout << configs[static_cast<size_t>(classements[0][rang])];
        } else {
            std::cout << "AUCUNE";
        }
        std::cout << '\n';
    }
    return 0;
}
