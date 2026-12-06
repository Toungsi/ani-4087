#include <iostream>
#include <string>

int main() {
    long long vitesse = 0;
    long long pas = 0;
    long long nbImages = 0;
    long long nbBoucles = 0;

    if (!(std::cin >> vitesse >> pas >> nbImages >> nbBoucles)) {
        return 0;
    }

    // Vitesse (mm/s) fois duree (ms) : micrometres.
    const long long attendue = nbImages * vitesse * pas;
    std::cout << "ATTENDUE " << attendue << '\n';

    long long fausses = 0;

    for (long long i = 1; i <= nbBoucles; ++i) {
        long long yeux = 0;
        std::string place;
        long long diviseur = 1;
        std::cin >> yeux >> place >> diviseur;

        // DEDANS : la mise a jour tourne une fois par oeil. DEHORS : une fois par image.
        const long long majParImage = (place == "DEDANS") ? yeux : 1;

        // La division se fait a la fin, sur le produit entier, tronquee vers zero.
        const long long position = nbImages * majParImage * vitesse * pas / diviseur;

        const char* verdict = "JUSTE";
        if (majParImage > diviseur) {
            verdict = "TROP_VITE";
        } else if (majParImage < diviseur) {
            verdict = "TROP_LENT";
        }
        if (majParImage != diviseur) {
            ++fausses;
        }

        std::cout << i << " MAJ " << majParImage << " POSITION " << position << ' ' << verdict
                  << '\n';
    }

    std::cout << "FAUSSES " << fausses << '\n';
    return 0;
}
