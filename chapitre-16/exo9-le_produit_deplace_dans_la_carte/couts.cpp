#include <cstdio>
#include <iostream>

// Les couts depassent deux milliards : on travaille en 64 bits.
typedef long long Entier;

struct Facon
{
    const char* nom;
    Entier cpu;
    Entier gpu;
    Entier cout;
};

int main()
{
    Entier r = 0;
    int k = 0;
    if (!(std::cin >> r >> k))
    {
        return 0;
    }

    for (int i = 0; i < k; ++i)
    {
        Entier o = 0;
        Entier s = 0;
        std::cin >> o >> s;

        Facon f[3];

        // PROCESSEUR : le dernier produit se fait aussi sur le processeur
        f[0].nom = "PROCESSEUR";
        f[0].cpu = 64 + 192 * o;
        f[0].gpu = 16 * o * s;

        // CARTE-GAUCHE : (uVP * uModele) * p -> 64 + 16 = 80 par sommet
        f[1].nom = "CARTE-GAUCHE";
        f[1].cpu = 64 + 128 * o;
        f[1].gpu = 80 * o * s;

        // CARTE-DROITE : uVP * (uModele * p) -> 16 + 16 = 32 par sommet
        f[2].nom = "CARTE-DROITE";
        f[2].cpu = 64 + 128 * o;
        f[2].gpu = 32 * o * s;

        Entier meilleur = 0;
        for (int j = 0; j < 3; ++j)
        {
            f[j].cout = r * f[j].cpu + f[j].gpu;
            if (j == 0 || f[j].cout < meilleur)
            {
                meilleur = f[j].cout;
            }
        }

        std::printf("SCENE %lld %lld\n", o, s);
        for (int j = 0; j < 3; ++j)
        {
            std::printf("%s CPU %lld GPU %lld COUT %lld\n", f[j].nom, f[j].cpu,
                        f[j].gpu, f[j].cout);
        }

        int nbGagnants = 0;
        int gagnant = 0;
        for (int j = 0; j < 3; ++j)
        {
            if (f[j].cout == meilleur)
            {
                ++nbGagnants;
                gagnant = j;
            }
        }

        if (nbGagnants > 1)
        {
            std::printf("GAGNANT EGALITE\n");
        }
        else
        {
            std::printf("GAGNANT %s\n", f[gagnant].nom);
        }
    }
    return 0;
}
