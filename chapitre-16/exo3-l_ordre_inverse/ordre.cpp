#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Vec3
{
    double x;
    double y;
    double z;
};

// Trois decimales, jamais de "-0.000".
static void Afficher(double v)
{
    if (std::fabs(v) < 0.0005)
    {
        v = 0.0;
    }
    std::printf("%.3f", v);
}

static void AfficherVec(const char* nom, const Vec3& v)
{
    std::printf("%s ", nom);
    Afficher(v.x);
    std::printf(" ");
    Afficher(v.y);
    std::printf(" ");
    Afficher(v.z);
    std::printf("\n");
}

// Rotation d'angle a (en radians) autour de l'axe Y.
static Vec3 TournerY(const Vec3& p, double a)
{
    const double c = std::cos(a);
    const double s = std::sin(a);
    Vec3 r = {p.x * c + p.z * s, p.y, -p.x * s + p.z * c};
    return r;
}

int main()
{
    const double pi = std::acos(-1.0);

    Vec3 pos = {0.0, 0.0, 0.0};
    double echelle = 1.0;
    Vec3 local = {0.0, 0.0, 0.0};
    int k = 0;

    std::cin >> pos.x >> pos.y >> pos.z;
    std::cin >> echelle;
    std::cin >> local.x >> local.y >> local.z;
    std::cin >> k;

    std::vector<double> angles(k);
    for (int i = 0; i < k; ++i)
    {
        std::cin >> angles[i];
    }

    // Le point mis a l'echelle, commun aux deux ordres
    const Vec3 mis = {local.x * echelle, local.y * echelle, local.z * echelle};

    for (int i = 0; i < k; ++i)
    {
        const double a = angles[i];
        const double rad = a * pi / 180.0;

        // Ordre BON : echelle, rotation, puis translation
        Vec3 bon = TournerY(mis, rad);
        bon.x += pos.x;
        bon.y += pos.y;
        bon.z += pos.z;

        // Ordre INVERSE : echelle, translation, puis rotation du tout
        const Vec3 deplace = {mis.x + pos.x, mis.y + pos.y, mis.z + pos.z};
        const Vec3 inverse = TournerY(deplace, rad);

        double affiche = a;
        if (std::fabs(affiche) < 0.5)
        {
            affiche = 0.0;
        }
        std::printf("ANGLE %.0f\n", affiche);
        AfficherVec("BON", bon);
        AfficherVec("INVERSE", inverse);
    }

    // Rayon du cercle que decrit la position dans l'ordre inverse
    std::printf("ORBITE ");
    Afficher(std::sqrt(pos.x * pos.x + pos.z * pos.z));
    std::printf("\n");
    return 0;
}
