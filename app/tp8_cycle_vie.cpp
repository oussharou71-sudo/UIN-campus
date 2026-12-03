#include <exception>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct Traceur {
    explicit Traceur(std::string nom) : nom_{std::move(nom)}
    {
        std::println("+construction {}", nom_);
    }
    Traceur(const Traceur& autre) : nom_{autre.nom_} { std::println("copie {}", nom_); }
    ~Traceur() { std::println("-destruction {}", nom_); }

    std::string nom_;
};

struct Fragile {
    explicit Fragile(bool echouer) : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }
    ~Fragile() { std::println("corps du destructeur de Fragile"); }

    Traceur premier_;
    Traceur second_;
};

void afficherBloc(std::string_view titre)
{
    std::println("\n=== {} ===", titre);
}

void variantePushSansReserve()
{
    afficherBloc("push_back sans reserve");
    std::vector<Traceur> objets;
    objets.push_back(Traceur{"A"});
    objets.push_back(Traceur{"B"});
    objets.push_back(Traceur{"C"});
}

void variantePushAvecReserve()
{
    afficherBloc("push_back avec reserve");
    std::vector<Traceur> objets;
    objets.reserve(3);
    objets.push_back(Traceur{"A"});
    objets.push_back(Traceur{"B"});
    objets.push_back(Traceur{"C"});
}

void varianteEmplaceSansReserve()
{
    afficherBloc("emplace_back sans reserve");
    std::vector<Traceur> objets;
    objets.emplace_back("A");
    objets.emplace_back("B");
    objets.emplace_back("C");
}

void varianteEmplaceAvecReserve()
{
    afficherBloc("emplace_back avec reserve");
    std::vector<Traceur> objets;
    objets.reserve(3);
    objets.emplace_back("A");
    objets.emplace_back("B");
    objets.emplace_back("C");
}

int main()
{
    afficherBloc("durée de vie et pointeur intelligent");
    {
        const Traceur& reference = Traceur{"temporaire prolongé"};
        std::println("référence utilisée : {}", reference.nom_);
        auto pointeur = std::make_unique<Traceur>("unique_ptr");
        std::println("pointeur utilisé : {}", pointeur->nom_);
    }

    afficherBloc("échec pendant la construction");
    try {
        Fragile objet{true};
    } catch (const std::exception& erreur) {
        std::println("exception : {}", erreur.what());
    }
    try {
        Fragile objet{false};
    } catch (const std::exception& erreur) {
        std::println("exception : {}", erreur.what());
    }

    variantePushSansReserve();
    variantePushAvecReserve();
    varianteEmplaceSansReserve();
    varianteEmplaceAvecReserve();
}
