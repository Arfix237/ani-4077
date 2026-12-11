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
    double f = 0.0;
    int bits = 0;
    int k = 0;
    std::cin >> f >> bits >> k;

    std::vector<double> plans(k);
    for (int i = 0; i < k; ++i)
    {
        std::cin >> plans[i];
    }

    double d1 = 0.0;
    double d2 = 0.0;
    double dalle = 0.0;
    double ecart = 0.0;
    std::cin >> d1 >> d2 >> dalle >> ecart;

    const double deuxB = std::pow(2.0, bits);

    std::vector<long long> comptes(k);
    for (int i = 0; i < k; ++i)
    {
        const double n = plans[i];

        // Niveaux entre d1 et d2 : multiplie par 2^B
        const double ecartZ = Profondeur(f, n, d2) - Profondeur(f, n, d1);
        const long long niveaux = std::llround(ecartZ / 2.0 * deuxB);
        comptes[i] = niveaux;

        // Valeur ecrite dans le tampon : multiplie par 2^B - 1
        const long long va = std::llround(
            (Profondeur(f, n, dalle) + 1.0) / 2.0 * (deuxB - 1.0));
        const long long vb = std::llround(
            (Profondeur(f, n, dalle + ecart) + 1.0) / 2.0 * (deuxB - 1.0));

        std::printf("PROCHE %.3f NIVEAUX %lld DALLES %lld %lld %s\n", n, niveaux,
                    va, vb, (va == vb) ? "COMBAT" : "SEPAREES");
    }

    // Le gain garde le premier compte comme reference
    if (k == 0 || comptes[0] == 0)
    {
        std::printf("GAIN AUCUN\n");
    }
    else
    {
        const double gain = static_cast<double>(comptes[k - 1])
                          / static_cast<double>(comptes[0]);
        std::printf("GAIN %.2f\n", gain);
    }
    return 0;
}
