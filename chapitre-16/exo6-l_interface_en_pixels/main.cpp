#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

struct Pastille
{
    double x;
    double y;
    double l;
    double h;
};

// Affiche v avec "decimales" decimales ; une valeur plus petite qu'une
// demi-unite de la derniere decimale s'affiche zero, sans signe moins.
static void Afficher(double v, int decimales)
{
    const double demi = 0.5 * std::pow(10.0, -decimales);
    if (std::fabs(v) < demi)
    {
        v = 0.0;
    }
    std::printf("%.*f", decimales, v);
}

int main()
{
    long long w0 = 0;
    long long h0 = 0;
    int n = 0;
    std::cin >> w0 >> h0 >> n;

    std::vector<Pastille> pastilles(n);
    for (int i = 0; i < n; ++i)
    {
        std::cin >> pastilles[i].x >> pastilles[i].y >> pastilles[i].l
                 >> pastilles[i].h;
    }

    int k = 0;
    std::cin >> k;

    int sorties = 0;

    for (int i = 0; i < k; ++i)
    {
        long long w = 0;
        long long h = 0;
        std::cin >> w >> h;

        const double sx = 2.0 / static_cast<double>(w);
        const double sy = 2.0 / static_cast<double>(h);

        // IDENTITE se calcule avec les tailles entieres
        const char* etat = "DEFORMEE";
        if (w == w0 && h == h0)
        {
            etat = "FIXE";
        }
        else if (w * h0 == h * w0)
        {
            etat = "DEPLACEE";
        }

        std::printf("FENETRE %lld %lld ORTHO ", w, h);
        Afficher(sx, 9);
        std::printf(" ");
        Afficher(sy, 9);
        std::printf(" IDENTITE %s\n", etat);

        const double kx = static_cast<double>(w) / static_cast<double>(w0);
        const double ky = static_cast<double>(h) / static_cast<double>(h0);

        for (int j = 0; j < n; ++j)
        {
            const Pastille& p = pastilles[j];

            // PIXELS : la pastille figee en coordonnees normalisees
            std::printf("%d PIXELS ", j + 1);
            Afficher(p.x * kx, 1);
            std::printf(" ");
            Afficher(p.y * ky, 1);
            std::printf(" ");
            Afficher(p.l * kx, 1);
            std::printf(" ");
            Afficher(p.h * ky, 1);
            std::printf("\n");

            // NDC : la pastille posee en pixels, via la projection
            const double wd = static_cast<double>(w);
            const double hd = static_cast<double>(h);
            const double x0 = 2.0 * p.x / wd - 1.0;
            const double y0 = 2.0 * p.y / hd - 1.0;
            const double x1 = 2.0 * (p.x + p.l) / wd - 1.0;
            const double y1 = 2.0 * (p.y + p.h) / hd - 1.0;

            const bool dedans = x0 >= -1.0 && y0 >= -1.0 && x1 <= 1.0
                             && y1 <= 1.0;
            if (!dedans)
            {
                ++sorties;
            }

            std::printf("%d NDC ", j + 1);
            Afficher(x0, 3);
            std::printf(" ");
            Afficher(y0, 3);
            std::printf(" ");
            Afficher(x1, 3);
            std::printf(" ");
            Afficher(y1, 3);
            std::printf(dedans ? " DEDANS\n" : " SORT\n");
        }
    }

    std::printf("SORTIES %d\n", sorties);
    return 0;
}
