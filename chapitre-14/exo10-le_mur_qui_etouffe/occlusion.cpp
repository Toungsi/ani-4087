#include <cstdio>
#include <iostream>
#include <vector>

struct Point {
    long long x;
    long long z;
};

struct Mur {
    Point a;
    Point b;
};

static int orientation(Point p, Point q, Point r) {
    const long long v = (q.x - p.x) * (r.z - p.z) - (q.z - p.z) * (r.x - p.x);
    if (v > 0) {
        return 1;
    }
    if (v < 0) {
        return -1;
    }
    return 0;
}

static long long minimum(long long a, long long b) {
    return a < b ? a : b;
}

static long long maximum(long long a, long long b) {
    return a > b ? a : b;
}

static bool surSegment(Point p, Point q, Point r) {
    return r.x >= minimum(p.x, q.x) && r.x <= maximum(p.x, q.x) &&
           r.z >= minimum(p.z, q.z) && r.z <= maximum(p.z, q.z);
}

static bool secoupent(Point p1, Point q1, Point p2, Point q2) {
    const int o1 = orientation(p1, q1, p2);
    const int o2 = orientation(p1, q1, q2);
    const int o3 = orientation(p2, q2, p1);
    const int o4 = orientation(p2, q2, q1);

    if (o1 != o2 && o3 != o4) {
        return true;
    }
    if (o1 == 0 && surSegment(p1, q1, p2)) {
        return true;
    }
    if (o2 == 0 && surSegment(p1, q1, q2)) {
        return true;
    }
    if (o3 == 0 && surSegment(p2, q2, p1)) {
        return true;
    }
    if (o4 == 0 && surSegment(p2, q2, q1)) {
        return true;
    }
    return false;
}

static bool bloque(Point auditeur, Point cible, const std::vector<Mur>& murs) {
    for (size_t i = 0; i < murs.size(); ++i) {
        if (secoupent(auditeur, cible, murs[i].a, murs[i].b)) {
            return true;
        }
    }
    return false;
}

static long long valeurAbsolue(long long v) {
    return v < 0 ? -v : v;
}

int main() {
    long long e = 0;
    Point source = {0, 0};
    std::cin >> e >> source.x >> source.z;

    long long nbMurs = 0;
    std::cin >> nbMurs;
    std::vector<Mur> murs(static_cast<size_t>(nbMurs > 0 ? nbMurs : 0));
    for (long long i = 0; i < nbMurs; ++i) {
        Mur& m = murs[static_cast<size_t>(i)];
        std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z;
    }

    long long n = 0;
    std::cin >> n;

    const Point cibles[3] = {source, {source.x + e, source.z}, {source.x, source.z + e}};

    long long vPrecedent1 = 0;
    long long vPrecedent3 = 0;
    long long saut1 = 0;
    long long saut3 = 0;

    for (long long i = 1; i <= n; ++i) {
        Point l = {0, 0};
        std::cin >> l.x >> l.z;

        long long b3 = 0;
        long long b1 = 0;
        for (int r = 0; r < 3; ++r) {
            const bool est = bloque(l, cibles[r], murs);
            if (est) {
                ++b3;
            }
            if (r == 0 && est) {
                b1 = 1;
            }
        }

        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        const long long v3 = 1000 - (1400 * b3 + 3) / 6;
        const long long c3 = 1000 - 300 * b3;

        if (i > 1) {
            const long long s1 = valeurAbsolue(v1 - vPrecedent1);
            const long long s3 = valeurAbsolue(v3 - vPrecedent3);
            if (s1 > saut1) {
                saut1 = s1;
            }
            if (s3 > saut3) {
                saut3 = s3;
            }
        }
        vPrecedent1 = v1;
        vPrecedent3 = v3;

        std::printf("%lld UN %lld %lld %lld TROIS %lld %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
    }

    std::printf("SAUT_MAX UN %lld TROIS %lld\n", saut1, saut3);
    return 0;
}
