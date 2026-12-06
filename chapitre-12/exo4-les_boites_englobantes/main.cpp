#include <iostream>
#include <vector>

namespace {

struct Objet {
    long long x;
    long long z;
    long long hx;
    long long hz;
};

struct Vue {
    long long cx;
    long long cz;
    long long k;
};

// Tourne un point, deja exprime par rapport a la camera, de k quarts de tour.
void Tourner(long long k, long long& x, long long& z) {
    const long long ancienX = x;
    const long long ancienZ = z;
    switch (k) {
        case 1:
            x = ancienZ;
            z = -ancienX;
            break;
        case 2:
            x = -ancienX;
            z = -ancienZ;
            break;
        case 3:
            x = -ancienZ;
            z = ancienX;
            break;
        default:
            break;
    }
}

// Une boite est eliminee si ses quatre coins sont dehors d'un meme bord du champ.
bool EstElimine(long long minX, long long maxX, long long minZ, long long maxZ, const Vue& vue,
                long long fond) {
    const long long coinsX[4] = {minX, maxX, minX, maxX};
    const long long coinsZ[4] = {minZ, minZ, maxZ, maxZ};

    bool toutDroite = true;
    bool toutGauche = true;
    bool toutFond = true;

    for (int i = 0; i < 4; ++i) {
        long long x = coinsX[i] - vue.cx;
        long long z = coinsZ[i] - vue.cz;
        Tourner(vue.k, x, z);

        if (!(x + z > 0)) {
            toutDroite = false;
        }
        if (!(z - x > 0)) {
            toutGauche = false;
        }
        if (!(z < -fond)) {
            toutFond = false;
        }
    }
    return toutDroite || toutGauche || toutFond;
}

}  // namespace

int main() {
    long long fond = 0;
    long long nbVues = 0;
    if (!(std::cin >> fond >> nbVues)) {
        return 0;
    }

    std::vector<Vue> vues;
    for (long long j = 0; j < nbVues; ++j) {
        Vue v{0, 0, 0};
        std::cin >> v.cx >> v.cz >> v.k;
        vues.push_back(v);
    }

    if (nbVues <= 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    long long nbObjets = 0;
    std::cin >> nbObjets;
    std::vector<Objet> objets;
    for (long long i = 0; i < nbObjets; ++i) {
        Objet o{0, 0, 0, 0};
        std::cin >> o.x >> o.z >> o.hx >> o.hz;
        objets.push_back(o);
    }

    for (size_t j = 0; j < vues.size(); ++j) {
        long long elimJuste = 0;
        long long elimOubli = 0;

        for (const Objet& o : objets) {
            // Boite juste : dans l'espace du monde.
            if (EstElimine(o.x - o.hx, o.x + o.hx, o.z - o.hz, o.z + o.hz, vues[j], fond)) {
                ++elimJuste;
            }
            // Boite oubliee : la position de l'objet n'a pas ete ajoutee.
            if (EstElimine(-o.hx, o.hx, -o.hz, o.hz, vues[j], fond)) {
                ++elimOubli;
            }
        }

        std::cout << "VUE " << (j + 1) << " JUSTE ELIMINES " << elimJuste << " DESSINES "
                  << (nbObjets - elimJuste) << '\n';
        std::cout << "VUE " << (j + 1) << " OUBLI ELIMINES " << elimOubli << " DESSINES "
                  << (nbObjets - elimOubli) << '\n';
    }
    return 0;
}
