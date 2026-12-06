#include <iostream>
#include <string>
#include <vector>

int main() {
    long long nbPas = 0;
    if (!(std::cin >> nbPas)) {
        return 0;
    }

    long long ox = 0;
    long long oz = 0;
    for (long long i = 0; i < nbPas; ++i) {
        long long dx = 0;
        long long dz = 0;
        std::cin >> dx >> dz;
        ox += dx;
        oz += dz;
    }

    long long tx = 0;
    long long ty = 0;
    long long tz = 0;
    std::cin >> tx >> ty >> tz;

    // La camera recoit le decalage dans les deux versions.
    const long long camX = tx + ox;
    const long long camY = ty;
    const long long camZ = tz + oz;

    long long nbObjets = 0;
    std::cin >> nbObjets;

    std::cout << "DECALAGE " << ox << ' ' << oz << '\n';

    if (nbObjets <= 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    std::vector<std::string> decroches;

    for (long long i = 0; i < nbObjets; ++i) {
        std::string nom;
        std::string type;
        long long x = 0;
        long long y = 0;
        long long z = 0;
        std::cin >> nom >> type >> x >> y >> z;

        const bool suivi = (type == "S");

        // Version juste : tout ce qui est suivi recoit le decalage.
        const long long juX = suivi ? x + ox : x;
        const long long juY = y;
        const long long juZ = suivi ? z + oz : z;

        // Version a moitie : l'objet reste ou le monde etait.
        const long long moX = x;
        const long long moY = y;
        const long long moZ = z;

        std::cout << nom << " JUSTE " << (juX - camX) << ' ' << (juY - camY) << ' ' << (juZ - camZ)
                  << " MOITIE " << (moX - camX) << ' ' << (moY - camY) << ' ' << (moZ - camZ) << '\n';

        if (juX != moX || juY != moY || juZ != moZ) {
            decroches.push_back(nom);
        }
    }

    if (decroches.empty()) {
        std::cout << "DECROCHES AUCUN\n";
    } else {
        std::cout << "DECROCHES";
        for (const std::string& nom : decroches) {
            std::cout << ' ' << nom;
        }
        std::cout << '\n';
    }
    return 0;
}
