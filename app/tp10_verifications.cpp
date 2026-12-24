#include "../tp10/examen.hpp"
#include "uincampus/uincampus.hpp"

#include <cstddef>
#include <print>
#include <stdexcept>
#include <string>
#include <utility>

namespace {

void verifier(bool condition)
{
    if (!condition) {
        throw std::runtime_error("Échec d'une vérification du TP10");
    }
}

template <typename Exception, typename Action> void verifierRefus(Action action)
{
    bool refuse{false};
    try {
        action();
    } catch (const Exception&) {
        refuse = true;
    }
    verifier(refuse);
}

void verifierExamens()
{
    const auto a =
        Examen::planifier("MAT", "A", {.jour = 1, .debutMinutes = 480, .dureeMinutes = 60});
    const auto b =
        Examen::planifier("INF", "A", {.jour = 1, .debutMinutes = 510, .dureeMinutes = 60});
    const auto suite =
        Examen::planifier("PHY", "A", {.jour = 1, .debutMinutes = 540, .dureeMinutes = 30});
    const auto autreJour =
        Examen::planifier("ANG", "A", {.jour = 2, .debutMinutes = 480, .dureeMinutes = 60});
    const auto autreSalle =
        Examen::planifier("BIO", "B", {.jour = 1, .debutMinutes = 480, .dureeMinutes = 60});
    const Examen copie = a;
    verifier(Examen::nombrePlanifies() == 5);
    verifier(seChevauchent(a, b) && !seChevauchent(a, suite));
    verifier(!seChevauchent(a, autreJour) && !seChevauchent(a, autreSalle));
    verifier(seChevauchent(a, copie));
    verifierRefus<std::invalid_argument>([] {
        static_cast<void>(
            Examen::planifier("", "A", {.jour = 1, .debutMinutes = 480, .dureeMinutes = 60}));
    });
    verifierRefus<std::invalid_argument>([] {
        static_cast<void>(
            Examen::planifier("MAT", "A", {.jour = 7, .debutMinutes = 480, .dureeMinutes = 60}));
    });
    verifierRefus<std::invalid_argument>([] {
        static_cast<void>(
            Examen::planifier("MAT", "A", {.jour = 1, .debutMinutes = 1020, .dureeMinutes = 121}));
    });
    verifier(Examen::nombrePlanifies() == 5);
}

void verifierMatricules()
{
    for (const std::string texte : {"UIN-26-1", "ABC-2026-001", "UIN-2026-000", "UIN-20x6-001"}) {
        verifier(!uin::Matricule::estValide(texte));
        verifierRefus<std::invalid_argument>([&] { static_cast<void>(uin::Matricule{texte}); });
    }
    uin::Matricule::Generateur generateur{2026};
    const auto premier = generateur.suivant();
    verifier(premier.texte() == "UIN-2026-001" && premier.annee() == 2026 && premier.numero() == 1);
    verifier(generateur.suivant().texte() == "UIN-2026-002");
    verifier(generateur.suivant().texte() == "UIN-2026-003");
    uin::Matricule::Generateur dernier{2026, 999};
    verifierRefus<std::length_error>([&] { static_cast<void>(dernier.suivant()); });
    verifierRefus<std::invalid_argument>([] { static_cast<void>(uin::Matricule::Generateur{99}); });
}

void verifierClassement()
{
    uin::Promotion promotion{"B2"};
    const uin::UE ue{"MAT", "Mathématiques", 6};
    const double notes[]{18, 15.001, 15.004, 12};
    uin::Matricule::Generateur generateur{2026};
    for (double note : notes) {
        uin::Etudiant etudiant{
            {.matricule = generateur.suivant(), .nom = "Nom", .prenom = "Prénom"}};
        etudiant.enregistrerResultat(ue, uin::Note{note});
        promotion.inscrire(std::move(etudiant));
    }
    const auto lignes = promotion.classement();
    verifier(lignes.size() == 4);
    verifier(lignes[0].rang == 1 && lignes[1].rang == 2 && lignes[2].rang == 2 &&
             lignes[3].rang == 4);
    verifierRefus<std::invalid_argument>([&] {
        promotion.inscrire(uin::Etudiant{
            {.matricule = uin::Matricule{"UIN-2026-001"}, .nom = "Nom", .prenom = "Doublon"}});
    });
}

void verifierCapacite()
{
    uin::Promotion promotion{"B2"};
    uin::Matricule::Generateur generateur{2026};
    for (std::size_t i{0}; i < uin::Promotion::effectifMax; ++i) {
        promotion.inscrire(
            uin::Etudiant{{.matricule = generateur.suivant(), .nom = "Nom", .prenom = "Prénom"}});
    }
    verifierRefus<std::length_error>([&] {
        promotion.inscrire(
            uin::Etudiant{{.matricule = generateur.suivant(), .nom = "Nom", .prenom = "Prénom"}});
    });
    verifier(promotion.effectif() == uin::Promotion::effectifMax);
}

} // namespace

int main()
{
    verifierExamens();
    verifierMatricules();
    verifierClassement();
    verifierCapacite();
    std::println("Vérifications du TP10 réussies.");
}
