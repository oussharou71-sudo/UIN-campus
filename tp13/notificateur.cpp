#include "notificateur.hpp"

#include <algorithm>
#include <format>
#include <print>
#include <stdexcept>

namespace {

// Conserve les frontières des caractères UTF-8 lors de la simulation d'un SMS.
std::string_view limiterUtf8(std::string_view texte, std::size_t maximum)
{
    std::size_t caracteres{0};
    std::size_t octets{0};
    for (; octets < texte.size(); ++octets) {
        const auto octet = static_cast<unsigned char>(texte[octets]);
        if ((octet & 0xC0U) != 0x80U) {
            if (caracteres == maximum) {
                break;
            }
            ++caracteres;
        }
    }
    return texte.substr(0, octets);
}

} // namespace

void Notificateur::envoyer(std::string_view destinataire, std::string_view message)
{
    if (message.empty()) {
        throw std::invalid_argument("Message vide");
    }
    if (!destinataireValide(destinataire)) {
        throw std::invalid_argument(
            std::format("Destinataire invalide pour {} : {}", canal(), destinataire));
    }
    transmettre(destinataire, message);
    ++nombreEnvois_;
}

bool NotificateurSMS::destinataireValide(std::string_view numero) const
{
    constexpr std::string_view indicatif = "+227";
    return numero.size() == indicatif.size() + 8 && numero.starts_with(indicatif) &&
           std::ranges::all_of(numero.substr(indicatif.size()),
                               [](char c) { return c >= '0' && c <= '9'; });
}

void NotificateurSMS::transmettre(std::string_view numero, std::string_view message)
{
    std::println("[SMS → {}] {}", numero, limiterUtf8(message, longueurMax));
}

bool NotificateurCourriel::destinataireValide(std::string_view adresse) const
{
    const auto arobase = adresse.find('@');
    if (arobase == std::string_view::npos || arobase == 0 ||
        adresse.find('@', arobase + 1) != std::string_view::npos ||
        adresse.find_first_of(" \t\r\n") != std::string_view::npos) {
        return false;
    }
    const auto point = adresse.find('.', arobase + 1);
    return point != std::string_view::npos && point > arobase + 1 && point + 1 < adresse.size();
}

void NotificateurCourriel::transmettre(std::string_view adresse, std::string_view message)
{
    dernierDestinataire_ = adresse;
    std::println("[Courriel → {}] {}", adresse, message);
}

bool NotificateurCourriel::accuseRecu(std::string_view adresse) const
{
    return !adresse.empty() && adresse == dernierDestinataire_;
}
