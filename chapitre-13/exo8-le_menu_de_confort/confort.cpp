#include <iostream>
#include <string>
#include <vector>

namespace {

struct Reglage {
    std::string cle;
    std::string valeur;
    bool choisi;
};

bool EstDans(const std::string& valeur, const std::vector<std::string>& permises) {
    for (const std::string& p : permises) {
        if (valeur == p) {
            return true;
        }
    }
    return false;
}

// Un entier ne s'ecrit qu'avec des chiffres ; la longueur est limitee pour eviter tout depassement.
bool LireEntier(const std::string& texte, long long& resultat) {
    if (texte.empty() || texte.size() > 9) {
        return false;
    }
    long long valeur = 0;
    for (char c : texte) {
        if (c < '0' || c > '9') {
            return false;
        }
        valeur = valeur * 10 + (c - '0');
    }
    resultat = valeur;
    return true;
}

bool ValeurPermise(const std::string& cle, const std::string& valeur, std::string& normalisee) {
    normalisee = valeur;
    if (cle == "deplacement") {
        return EstDans(valeur, {"teleportation", "continu"});
    }
    if (cle == "rotation") {
        return EstDans(valeur, {"crans", "continue"});
    }
    if (cle == "vignettage") {
        return EstDans(valeur, {"aucun", "leger", "modere", "fort"});
    }
    long long nombre = 0;
    if (cle == "angle") {
        if (!LireEntier(valeur, nombre) || nombre < 15 || nombre > 90) {
            return false;
        }
        normalisee = std::to_string(nombre);
        return true;
    }
    if (cle == "vitesse") {
        if (!LireEntier(valeur, nombre) || nombre < 1000 || nombre > 3000) {
            return false;
        }
        normalisee = std::to_string(nombre);
        return true;
    }
    return false;
}

}  // namespace

int main() {
    // Les cinq reglages, dans l'ordre d'affichage, avec leur defaut prudent.
    std::vector<Reglage> reglages = {
        {"deplacement", "teleportation", false},
        {"rotation", "crans", false},
        {"angle", "30", false},
        {"vignettage", "modere", false},
        {"vitesse", "2500", false},
    };

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    long long nbLignes = 0;
    if (!(std::cin >> nbLignes)) {
        nbLignes = 0;
    }

    for (long long i = 0; i < nbLignes; ++i) {
        std::string cle;
        std::string valeur;
        if (!(std::cin >> cle >> valeur)) {
            break;
        }

        Reglage* trouve = nullptr;
        for (Reglage& r : reglages) {
            if (r.cle == cle) {
                trouve = &r;
            }
        }

        if (trouve == nullptr) {
            inconnues.push_back(cle);
            continue;
        }

        std::string normalisee;
        if (ValeurPermise(cle, valeur, normalisee)) {
            trouve->valeur = normalisee;
            trouve->choisi = true;
        } else {
            refuses.push_back(cle);
        }
    }

    for (const Reglage& r : reglages) {
        std::cout << r.cle << ' ' << r.valeur << ' ' << (r.choisi ? "CHOISI" : "DEFAUT") << '\n';
    }
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    std::cout << "REFUSES";
    if (refuses.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string& cle : refuses) {
        std::cout << ' ' << cle;
    }
    std::cout << '\n';

    std::cout << "INCONNUES";
    if (inconnues.empty()) {
        std::cout << " AUCUNE";
    }
    for (const std::string& cle : inconnues) {
        std::cout << ' ' << cle;
    }
    std::cout << '\n';
    return 0;
}
