#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string ip;
    std::string code;
    long long derniere;
};

int main() {
    long long delai = 0;
    long long n = 0;
    std::cin >> delai >> n;

    std::vector<Hote> hotes;
    long long arrivees = 0;
    long long partis = 0;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        std::string genre;
        std::cin >> t >> genre;

        std::string ip;
        std::string code;
        if (genre == "BALISE") {
            std::cin >> ip >> code;
        }

        std::vector<Hote> restants;
        for (size_t j = 0; j < hotes.size(); ++j) {
            if (t - hotes[j].derniere > delai) {
                std::printf("%lld PARTI %s %s\n", t, hotes[j].ip.c_str(), hotes[j].code.c_str());
                ++partis;
            } else {
                restants.push_back(hotes[j]);
            }
        }
        hotes = restants;

        if (genre == "BALISE") {
            bool connu = false;
            for (size_t j = 0; j < hotes.size(); ++j) {
                if (hotes[j].ip == ip && hotes[j].code == code) {
                    hotes[j].derniere = t;
                    connu = true;
                    break;
                }
            }
            if (!connu) {
                hotes.push_back({ip, code, t});
                ++arrivees;
            }
        } else if (hotes.empty()) {
            std::printf("%lld VIDE\n", t);
        } else {
            for (size_t j = 0; j < hotes.size(); ++j) {
                std::printf("%lld HOTE %s %s %lld\n", t, hotes[j].ip.c_str(), hotes[j].code.c_str(), t - hotes[j].derniere);
            }
        }
    }

    std::printf("ARRIVEES %lld PARTIS %lld\n", arrivees, partis);
    return 0;
}
