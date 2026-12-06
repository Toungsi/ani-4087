#include <iostream>
#include <string>
#include <vector>

namespace {

struct Evenement {
    long long t;
    std::string type;
    std::string genre;
};

struct Segment {
    long long debut;
    long long fin;
    std::string genre;
    std::string risque;
};

std::string RisqueDuGenre(const std::string& genre) {
    if (genre == "TETE" || genre == "MARCHE") {
        return "NUL";
    }
    if (genre == "CONSTANTE") {
        return "FAIBLE";
    }
    if (genre == "ACCELERE" || genre == "VERTICAL") {
        return "FORT";
    }
    return "TRES_FORT";  // ROTATION et SUBI.
}

}  // namespace

int main() {
    long long duree = 0;
    long long nbEvenements = 0;
    if (!(std::cin >> duree >> nbEvenements)) {
        return 0;
    }

    std::vector<Evenement> evenements;
    for (long long i = 0; i < nbEvenements; ++i) {
        Evenement e;
        if (!(std::cin >> e.t >> e.type >> e.genre)) {
            break;
        }
        evenements.push_back(e);
    }

    // Un segment commence a un MOUVEMENT et dure jusqu'au MOUVEMENT suivant, ou jusqu'a T.
    // Les signes ne coupent pas un segment.
    std::vector<Segment> segments;
    for (size_t i = 0; i < evenements.size(); ++i) {
        if (evenements[i].type != "MOUVEMENT") {
            continue;
        }
        long long fin = duree;
        for (size_t j = i + 1; j < evenements.size(); ++j) {
            if (evenements[j].type == "MOUVEMENT") {
                fin = evenements[j].t;
                break;
            }
        }
        segments.push_back({evenements[i].t, fin, evenements[i].genre,
                            RisqueDuGenre(evenements[i].genre)});
    }

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    }
    for (const Segment& s : segments) {
        std::cout << "SEGMENT " << s.debut << ' ' << s.fin << ' ' << s.genre << ' ' << s.risque
                  << '\n';
    }

    bool signeTrouve = false;
    long long instantSigne = 0;
    std::string genreSigne;
    for (const Evenement& e : evenements) {
        if (e.type == "SIGNE") {
            signeTrouve = true;
            instantSigne = e.t;
            genreSigne = e.genre;
            break;
        }
    }

    const long long arret = signeTrouve ? instantSigne : duree;

    if (signeTrouve) {
        std::cout << "PREMIER_SIGNE " << instantSigne << ' ' << genreSigne << '\n';
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }
    std::cout << "ARRET " << arret << '\n';

    // Secondes passees en segment FORT ou TRES_FORT avant l'arret.
    long long conflit = 0;
    for (const Segment& s : segments) {
        if (s.risque != "FORT" && s.risque != "TRES_FORT") {
            continue;
        }
        const long long fin = s.fin < arret ? s.fin : arret;
        if (fin > s.debut) {
            conflit += fin - s.debut;
        }
    }

    std::cout << "CONFLIT " << conflit << '\n';
    std::cout << "DE_TROP " << (duree - arret) << '\n';
    return 0;
}
