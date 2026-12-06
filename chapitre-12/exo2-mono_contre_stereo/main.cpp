#include <iostream>
#include <string>
#include <vector>

int main() {
    long long nbTaches = 0;
    if (!(std::cin >> nbTaches)) {
        return 0;
    }

    long long mono = 0;
    long long stereo = 0;
    std::vector<std::string> doublent;

    for (long long i = 0; i < nbTaches; ++i) {
        std::string nom;
        long long coutOeil = 0;
        std::string dependance;
        std::cin >> nom >> coutOeil >> dependance;

        mono += coutOeil;
        if (dependance == "V") {
            // Ce qui depend du point de vue se fait une fois par oeil.
            stereo += 2 * coutOeil;
            doublent.push_back(nom);
        } else {
            stereo += coutOeil;
        }
    }

    const long long naif = 2 * mono;
    const long long economie = naif - stereo;

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        std::cout << "RAPPORT " << (stereo * 100 / mono) << '\n';
    }
    std::cout << "NAIF " << naif << '\n';
    std::cout << "ECONOMIE " << economie << '\n';

    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& nom : doublent) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
    return 0;
}
