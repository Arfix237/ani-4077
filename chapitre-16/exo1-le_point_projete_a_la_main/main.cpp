#include <cmath>
#include <cstdio>
#include <iostream>

struct Vec3
{
    double x;
    double y;
    double z;
};

static double Scalaire(const Vec3& a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static Vec3 Vectoriel(const Vec3& a, const Vec3& b)
{
    Vec3 r = {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
              a.x * b.y - a.y * b.x};
    return r;
}

static Vec3 Normaliser(const Vec3& a)
{
    const double l = std::sqrt(Scalaire(a, a));
    Vec3 r = {a.x / l, a.y / l, a.z / l};
    return r;
}

// Trois decimales, jamais de "-0.000".
static void Afficher(double v)
{
    if (std::fabs(v) < 0.0005)
    {
        v = 0.0;
    }
    std::printf("%.3f", v);
}

static bool Dans(double v)
{
    return v >= -1.0 && v <= 1.0;
}

int main()
{
    const double pi = std::acos(-1.0);

    Vec3 oeil = {0.0, 0.0, 0.0};
    Vec3 cible = {0.0, 0.0, 0.0};
    double champ = 0.0;
    double aspect = 0.0;
    double n = 0.0;
    double f = 0.0;
    int nb = 0;

    std::cin >> oeil.x >> oeil.y >> oeil.z;
    std::cin >> cible.x >> cible.y >> cible.z;
    std::cin >> champ >> aspect >> n >> f;
    std::cin >> nb;

    // La vue : avant, droite, haut, dans cet ordre
    const Vec3 vers = {cible.x - oeil.x, cible.y - oeil.y, cible.z - oeil.z};
    const Vec3 avant = Normaliser(vers);
    const Vec3 monde = {0.0, 1.0, 0.0};
    const Vec3 droite = Normaliser(Vectoriel(avant, monde));
    const Vec3 haut = Vectoriel(droite, avant);

    // La projection : champ converti en radians avant la tangente
    const double t = std::tan(champ * pi / 180.0 / 2.0);
    const double a = (f + n) / (n - f);
    const double b = 2.0 * f * n / (n - f);

    for (int k = 1; k <= nb; ++k)
    {
        Vec3 p = {0.0, 0.0, 0.0};
        std::cin >> p.x >> p.y >> p.z;

        const Vec3 d = {p.x - oeil.x, p.y - oeil.y, p.z - oeil.z};
        const double vx = Scalaire(droite, d);
        const double vy = Scalaire(haut, d);
        const double vz = -Scalaire(avant, d);

        const double cx = vx / (aspect * t);
        const double cy = vy / t;
        const double cz = a * vz + b;
        const double w = -vz;

        std::printf("%d ", k);
        Afficher(w);

        // On teste w avant de diviser
        if (w <= 0.0)
        {
            std::printf(" DERRIERE\n");
            continue;
        }

        const double x = cx / w;
        const double y = cy / w;
        const double z = cz / w;

        // Les trois coordonnees sont testees avant l'arrondi
        const bool visible = Dans(x) && Dans(y) && Dans(z);

        std::printf(" ");
        Afficher(x);
        std::printf(" ");
        Afficher(y);
        std::printf(" ");
        Afficher(z);
        std::printf(visible ? " VISIBLE\n" : " HORS\n");
    }
    return 0;
}
