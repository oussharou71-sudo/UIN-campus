#include "../tp13/notificateur.hpp"

#include <exception>
#include <memory>
#include <print>
#include <string_view>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<Notificateur>> canaux;
    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());
    constexpr std::string_view message = "UIN : les résultats du semestre 1 sont disponibles.";
    const auto tenter = [&](Notificateur& notificateur, std::string_view destinataire) {
        try {
            notificateur.envoyer(destinataire, message);
        } catch (const std::exception& erreur) {
            std::println(stderr, "Échec : {}", erreur.what());
        }
    };
    tenter(*canaux[0], "+22790123456");
    tenter(*canaux[0], "90123456");
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenter(*canaux[1], "adresse-invalide");

    std::println("\nStatistiques :");
    for (const auto& canal : canaux) {
        std::println(" {:<9} {} envoi(s)", canal->canal(), canal->nombreEnvois());
    }
    std::println("\nAccusés de réception :");
    for (const auto& canal : canaux) {
        if (const auto* suivi = dynamic_cast<const AvecAccuseReception*>(canal.get())) {
            std::println(" {} : reçu = {}", canal->canal(),
                         suivi->accuseRecu("a.moussa@etudiant.uin.ne"));
        } else {
            std::println(" {} : non pris en charge", canal->canal());
        }
    }
}
