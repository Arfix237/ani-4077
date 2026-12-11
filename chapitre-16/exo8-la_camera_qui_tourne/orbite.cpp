#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

struct Vec3
{
    double x;
    double y;
    double z;
};

// Valeur affichee : une valeur de moins de 0.0005 s'affiche 0.000.
static void Afficher(double v)
{
    if (std::fabs(v) < 0.0005)
    {
        v = 0.0;
    }
    std::printf("%.3f", v);
}

static void AfficherVec(const Vec3& v)
{
    Afficher(v.x);
    std::printf(" ");
    Afficher(v.y);
    std::printf(" ");
    Afficher(v.z);
}

static double Longueur(const Vec3& v)
{
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

int main()
{
    const double pi = std::acos(-1.0);

    Vec3 cible = {0.0, 0.0, 0.0};
    double rayon = 0.0;
    std::string mode;
    double vitesse = 0.0;
    int k = 0;

    std::cin >> cible.x >> cible.y >> cible.z;
    std::cin >> rayon >> mode >> vitesse >> k;

    bool aReference = false;
    Vec3 derniere = {0.0, 0.0, 0.0};
    int degeneres = 0;
    int retournements = 0;

    for (int i = 0; i < k; ++i)
    {
        // On relit l'instant comme texte pour le reafficher tel quel.
        std::string texte;
        std::cin >> texte;
        const double t = std::stod(texte);

        // Angle en degres, puis en radians
        const double a = vitesse * t / 1000.0;
        const double rad = a * pi / 180.0;

        Vec3 oeil = cible;
        if (mode == "HORIZONTAL")
        {
            oeil.x = cible.x + rayon * std::cos(rad);
            oeil.z = cible.z + rayon * std::sin(rad);
        }
        else
        {
            oeil.x = cible.x + rayon * std::cos(rad);
            oeil.y = cible.y + rayon * std::sin(rad);
        }

        // avant = cible - oeil, normalise
        Vec3 avant = {cible.x - oeil.x, cible.y - oeil.y, cible.z - oeil.z};
        const double la = Longueur(avant);
        if (la > 0.0)
        {
            avant.x /= la;
            avant.y /= la;
            avant.z /= la;
        }

        // droite = avant x (0, 1, 0) = (-avant.z, 0, avant.x)
        Vec3 droite = {-avant.z, 0.0, avant.x};
        const double ld = Longueur(droite);

        std::printf("%s OEIL ", texte.c_str());
        AfficherVec(oeil);

        if (ld < 0.001)
        {
            // Degenere : pas de normalisation, pas de reference
            ++degeneres;
            std::printf(" DEGENERE\n");
            continue;
        }

        droite.x /= ld;
        droite.y /= ld;
        droite.z /= ld;

        std::printf(" DROITE ");
        AfficherVec(droite);
        std::printf("\n");

        if (aReference)
        {
            const double dot = droite.x * derniere.x + droite.y * derniere.y
                             + droite.z * derniere.z;
            if (dot < 0.0)
            {
                ++retournements;
            }
        }
        derniere = droite;
        aReference = true;
    }

    std::printf("DEGENERES %d\n", degeneres);
    std::printf("RETOURNEMENTS %d\n", retournements);
    return 0;
}
