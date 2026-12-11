#include <cmath>
#include <cstdio>
#include <iostream>

static void Afficher(double v)
{
    if (std::fabs(v) < 0.0000005)
    {
        v = 0.0;
    }
    std::printf("%.6f", v);
}

static const char* Raison(double champ, double aspect, double n, double f)
{
    if (!(champ > 0.0 && champ < 180.0))
    {
        return "CHAMP";
    }
    if (!(aspect > 0.0))
    {
        return "ASPECT";
    }
    if (!(n > 0.0))
    {
        return "PROCHE";
    }
    if (!(f > n))
    {
        return "LOINTAIN";
    }
    return nullptr;
}

int main()
{
    const double pi = std::acos(-1.0);
    int k = 0;
    if (!(std::cin >> k))
    {
        return 0;
    }

    for (int i = 1; i <= k; ++i)
    {
        double champ = 0.0;
        double aspect = 0.0;
        double n = 0.0;
        double f = 0.0;
        std::cin >> champ >> aspect >> n >> f;

        const char* raison = Raison(champ, aspect, n, f);
        if (raison != nullptr)
        {
            std::printf("MATRICE %d INVALIDE %s\n", i, raison);
            continue;
        }

        // Champ de vue converti en radians
        const double t = std::tan(champ * pi / 180.0 / 2.0);

        double m[16] = {0.0};
        m[0] = 1.0 / (aspect * t);
        m[5] = 1.0 / t;
        m[10] = (f + n) / (n - f);
        m[11] = -1.0;
        m[14] = 2.0 * f * n / (n - f);

        std::printf("MATRICE %d\n", i);
        for (int c = 0; c < 4; ++c)
        {
            std::printf("COLONNE %d ", c);
            for (int r = 0; r < 4; ++r)
            {
                Afficher(m[4 * c + r]);
                if (r < 3)
                {
                    std::printf(" ");
                }
            }
            std::printf("\n");
        }

        // Verification par produit : le point (0, 0, -d, 1)
        const double dProche = n;
        const double dLoin = f;

        const double zProche = m[10] * -dProche + m[14];
        const double wProche = m[11] * -dProche;
        const double zLoin = m[10] * -dLoin + m[14];
        const double wLoin = m[11] * -dLoin;

        std::printf("PROCHE ");
        Afficher(zProche / wProche);
        std::printf("\n");
        std::printf("LOINTAIN ");
        Afficher(zLoin / wLoin);
        std::printf("\n");
    }
    return 0;
}