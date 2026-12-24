#include <cstdio>
#include <iostream>
#include <string>

struct Type {
    long long taille;
    long long alignement;
};

static Type decrit(const std::string& nom) {
    if (nom == "U8" || nom == "BOOL") {
        return {1, 1};
    }
    if (nom == "U16") {
        return {2, 2};
    }
    if (nom == "U32" || nom == "F32") {
        return {4, 4};
    }
    if (nom == "F64") {
        return {8, 8};
    }
    if (nom == "VEC3") {
        return {12, 4};
    }
    if (nom == "QUAT") {
        return {16, 4};
    }
    return {28, 4};
}

static long long arrondiAuMultiple(long long valeur, long long multiple) {
    return ((valeur + multiple - 1) / multiple) * multiple;
}

int main() {
    long long k = 0;
    std::cin >> k;

    long long fin = 0;
    long long brut = 0;
    long long plusGrandAlignement = 1;

    for (long long i = 1; i <= k; ++i) {
        std::string nom;
        std::cin >> nom;
        const Type t = decrit(nom);

        const long long debut = arrondiAuMultiple(fin, t.alignement);
        fin = debut + t.taille;
        brut += t.taille;
        if (t.alignement > plusGrandAlignement) {
            plusGrandAlignement = t.alignement;
        }
        std::printf("%lld %s %lld\n", i, nom.c_str(), debut);
    }

    const long long structure = (k > 0) ? arrondiAuMultiple(fin, plusGrandAlignement) : 0;
    const long long datagramme = structure + 28;

    std::printf("BRUT %lld\n", brut);
    std::printf("STRUCTURE %lld\n", structure);
    std::printf("DATAGRAMME %lld\n", datagramme);

    long long l = 0;
    std::cin >> l;
    for (long long i = 0; i < l; ++i) {
        long long p = 0;
        long long h = 0;
        std::cin >> p >> h;
        const long long octets = structure * p * h;
        const long long dixiemes = (octets * 10 + 512) / 1024;
        std::printf("%lld %lld %lld %lld.%lld\n", p, h, octets, dixiemes / 10, dixiemes % 10);
    }
    return 0;
}
