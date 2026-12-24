#include "../tp11/matrice.hpp"
#include "uincampus/uincampus.hpp"

#include <cmath>
#include <format>
#include <iostream>
#include <print>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

void verifier(bool condition)
{
    if (!condition) {
        throw std::runtime_error("Échec d'une vérification du TP11");
    }
}

template <typename Action> void verifierDimensions(Action action)
{
    bool refuse{false};
    try {
        action();
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse);
}

void verifierMatrice()
{
    Matrice a{{1, 2}, {3, 4}};
    const Matrice b{{5, 6}, {7, 8}};
    verifier(a + b == Matrice{{6, 8}, {10, 12}});
    verifier(b - a == Matrice{{4, 4}, {4, 4}});
    verifier(a * 2 == 2 * a && a * 2 == Matrice{{2, 4}, {6, 8}});
    verifier(a * b == Matrice{{19, 22}, {43, 50}});
    verifier(a.transposee() == Matrice{{1, 3}, {2, 4}});
    a(0, 1) = 9;
    const Matrice& lecture = a;
    verifier(lecture(0, 1) == 9);
#if defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202110L
    a[1, 0] = 10;
    verifier(lecture[1, 0] == 10);
#endif
    a += b;
    a -= b;
    a *= 2;
    verifier(a(0, 1) == 18);
    verifierDimensions([] { static_cast<void>(Matrice{{1, 2}, {3}}); });
    verifierDimensions([] { static_cast<void>(Matrice(2, 3) + Matrice(3, 2)); });
    verifierDimensions([] { static_cast<void>(Matrice(2, 3) * Matrice(2, 2)); });
}

void verifierTypesValeur()
{
    using namespace uin::litteraux;
    const auto note = 14.5_note;
    const uin::Matricule matricule{"UIN-2026-001"};
    verifier(note < 16_note && 16_note == uin::Note{16});
    verifier(matricule == "UIN-2026-001" && "UIN-2026-001" == matricule);
    verifier(matricule < uin::Matricule{"UIN-2026-002"});
    verifier(std::format("{:.2f}", note) == "14.50");
    verifier(std::format("{}", matricule) == "UIN-2026-001");
    verifier(std::format("{}", uin::Mention::Bien) == "Bien");
    std::ostringstream flux;
    flux << note << ' ' << matricule;
    verifier(flux.str() == "14.5 UIN-2026-001");
    const uin::UE poo{"INF201", "POO", 6};
    const uin::UE bdd{"INF203", "Bases de données", 4};
    const uin::Etudiant etudiant{{.matricule = matricule, .nom = "Moussa", .prenom = "Aïssata"},
                                 {{.ue = poo, .note = 14.5_note}, {.ue = bdd, .note = 16_note}}};
    verifier(etudiant.meilleurResultat().ue.code() == "INF203");
    verifierDimensions([] { static_cast<void>(21_note); });
}

} // namespace

int main()
{
    verifierMatrice();
    verifierTypesValeur();
    const Matrice notes{{12, 15, 9}, {14, 11, 16}, {8, 10, 12}, {17, 13.5, 15}};
    const Matrice coefficients{{4}, {3}, {2}};
    const Matrice moyennes = (notes * coefficients) * (1.0 / 9.0);
    verifier(std::abs(moyennes(0, 0) - 111.0 / 9.0) < 1e-9);
    std::cout << "Notes :\n" << notes << "Moyennes pondérées :\n" << moyennes;
    std::println("Vérifications du TP11 réussies.");
}
