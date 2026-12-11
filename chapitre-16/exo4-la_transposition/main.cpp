#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

// Trois decimales, jamais de "-0.000".
static std::string Texte(double v)
{
    if (std::fabs(v) < 0.0005)
    {
        v = 0.0;
    }
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.3f", v);
    return std::string(tampon);
}

static bool Dans(double v)
{
    return v >= -1.0 && v <= 1.0;
}

// Projette (x, y, z, 1) et renvoie la fin de ligne ecrite apres le mot
// COLONNES ou LIGNES. "colonnes" choisit la lecture des seize coefficients.
static std::string Projeter(const double m[16], double x, double y, double z,
                            bool colonnes)
{
    const double p[4] = {x, y, z, 1.0};
    double c[4] = {0.0, 0.0, 0.0, 0.0};

    for (int r = 0; r < 4; ++r)
    {
        for (int j = 0; j < 4; ++j)
        {
            const double coef = colonnes ? m[4 * j + r] : m[4 * r + j];
            c[r] += coef * p[j];
        }
    }

    const double w = c[3];
    if (w <= 0.0)
    {
        return "DERRIERE";
    }

    const double sx = c[0] / w;
    const double sy = c[1] / w;
    const double sz = c[2] / w;
    const bool visible = Dans(sx) && Dans(sy) && Dans(sz);

    return Texte(sx) + " " + Texte(sy) + " " + Texte(sz)
         + (visible ? " VISIBLE" : " HORS");
}

int main()
{
    double m[16];
    for (int i = 0; i < 16; ++i)
    {
        std::cin >> m[i];
    }

    int nb = 0;
    std::cin >> nb;

    int changes = 0;
    for (int k = 1; k <= nb; ++k)
    {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
        std::cin >> x >> y >> z;

        const std::string colonnes = Projeter(m, x, y, z, true);
        const std::string lignes = Projeter(m, x, y, z, false);

        std::printf("%d COLONNES %s\n", k, colonnes.c_str());
        std::printf("%d LIGNES %s\n", k, lignes.c_str());

        // On compare les lignes ecrites, pas les nombres bruts
        if (colonnes != lignes)
        {
            ++changes;
        }
    }

    bool symetrique = true;
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (m[4 * i + j] != m[4 * j + i])
            {
                symetrique = false;
            }
        }
    }

    std::printf("CHANGES %d\n", changes);
    std::printf("SYMETRIQUE %s\n", symetrique ? "OUI" : "NON");
    return 0;
}
