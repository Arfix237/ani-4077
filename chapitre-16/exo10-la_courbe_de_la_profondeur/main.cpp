#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

// Affiche un nombre avec "decimales" decimales, sans jamais afficher "-0.000".
static void Afficher(double v, int decimales)
{
    const double seuil = (decimales == 3) ? 0.0005 : 0.005;
    if (std::fabs(v) < seuil)
    {
        v = 0.0;
    }
    std::printf("%.*f", decimales, v);
}

// Distance ou la profondeur normalisee vaut z (formule inversee, exacte).
static double Distance(double f, double n, double z)
{
    return 2.0 * f * n / ((f + n) - z * (f - n));
}

int main()
{
    double f = 0.0;
    int k = 0;
    if (!(std::cin >> f >> k))
    {
        return 0;
    }

    std::vector<double> plans(k);
    for (int i = 0; i < k; ++i)
    {
        std::cin >> plans[i];
    }

    int m = 0;
    std::cin >> m;
    std::vector<double> valeurs(m);
    for (int i = 0; i < m; ++i)
    {
        std::cin >> valeurs[i];
    }

    for (int i = 0; i < k; ++i)
    {
        const double n = plans[i];

        std::printf("PROCHE ");
        Afficher(n, 3);
        std::printf("\n");

        for (int j = 0; j < m; ++j)
        {
            const double z = valeurs[j];
            std::printf("Z ");
            Afficher(z, 3);
            if (z < -1.0 || z > 1.0)
            {
                std::printf(" HORS\n");
            }
            else
            {
                std::printf(" DISTANCE ");
                Afficher(Distance(f, n, z), 3);
                std::printf("\n");
            }
        }

        // MOITIE : distance ou z vaut 0, repetee pour chaque plan proche
        const double moitie = Distance(f, n, 0.0);
        const double pourcent = 100.0 * (moitie - n) / (f - n);
        std::printf("MOITIE ");
        Afficher(moitie, 3);
        std::printf(" POURCENT ");
        Afficher(pourcent, 2);
        std::printf("\n");
    }
    return 0;
}