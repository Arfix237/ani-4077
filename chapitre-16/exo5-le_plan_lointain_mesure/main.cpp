#include <cmath>
#include <cstdio>
#include <iostream>
#include <vector>

// Profondeur normalisee d'un point situe a la distance d devant l'oeil.
static double Profondeur(double f, double n, double d)
{
    return (f + n) / (f - n) - 2.0 * f * n / ((f - n) * d);
}

int main()
{
    double n = 0.0;
    int bits = 0;
    double d1 = 0.0;
    double d2 = 0.0;
    int k = 0;

    std::cin >> n >> bits >> d1 >> d2 >> k;

    std::vector<long long> plans(k);
    for (int i = 0; i < k; ++i)
    {
        std::cin >> plans[i];
    }

    const double deuxB = std::pow(2.0, bits);

    bool aReference = false;
    long long reference = 0;

    for (int i = 0; i < k; ++i)
    {
        const double f = static_cast<double>(plans[i]);

        // Un plan egal a d2 n'est pas coupe
        if (d2 > f)
        {
            std::printf("LOINTAIN %lld COUPE\n", plans[i]);
            continue;
        }

        const double ecartZ = Profondeur(f, n, d2) - Profondeur(f, n, d1);
        const long long niveaux = std::llround(ecartZ / 2.0 * deuxB);

        // La reference est le premier plan non coupe de la liste
        if (!aReference)
        {
            aReference = true;
            reference = niveaux;
        }

        double perte = 0.0;
        if (reference != 0)
        {
            perte = 100.0 * static_cast<double>(reference - niveaux)
                  / static_cast<double>(reference);
        }
        if (std::fabs(perte) < 0.005)
        {
            perte = 0.0;
        }

        std::printf("LOINTAIN %lld NIVEAUX %lld PERTE %.2f\n", plans[i], niveaux,
                    perte);
    }

    if (!aReference)
    {
        std::printf("AUCUN\n");
    }
    return 0;
}
