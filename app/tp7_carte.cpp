#include "uincampus/carte_campus.hpp"

#include <exception>
#include <print>

int main()
{
    try {
        uin::CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5'000);
        static_cast<void>(carte.payer(1'500, "Cafétéria"));
        if (!carte.payer(4'000, "Reprographie")) {
            std::println("Paiement de 4 000 F refusé : solde insuffisant ({} F)", carte.solde());
        }
        std::println("\nHistorique de la carte {} :", carte.numero());
        for (const auto& [type, montant, libelle, soldeApres] : carte.historique()) {
            const auto signe = type == uin::TypeOperation::Recharge ? montant : -montant;
            std::println("{:<12} {:>+8} F   solde {:>7} F", libelle, signe, soldeApres);
        }
        carte.bloquer();
        carte.recharger(1'000);
    } catch (const std::exception& erreur) {
        std::println(stderr, "Erreur : {}", erreur.what());
    }
}
