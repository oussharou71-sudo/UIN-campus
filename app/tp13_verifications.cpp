#include "../tp13/notificateur.hpp"
#include "uincampus/uincampus.hpp"

#include <array>
#include <cmath>
#include <print>
#include <span>
#include <stdexcept>
#include <string_view>
#include <type_traits>

static_assert(std::is_abstract_v<uin::Personne>);
static_assert(std::has_virtual_destructor_v<uin::Personne>);
static_assert(!std::is_copy_constructible_v<uin::Personne>);
static_assert(std::is_abstract_v<uin::ModeEvaluation>);
static_assert(std::has_virtual_destructor_v<Notificateur>);

namespace {

void verifier(bool condition)
{
    if (!condition) {
        throw std::runtime_error("Échec d'une vérification du TP13");
    }
}

template <typename Action> void verifierRefus(Action action)
{
    bool refuse{false};
    try {
        action();
    } catch (const std::invalid_argument&) {
        refuse = true;
    }
    verifier(refuse);
}

class EchecTransmission final : public Notificateur {
  public:
    [[nodiscard]] std::string_view canal() const override { return "Test"; }

  private:
    [[nodiscard]] bool destinataireValide(std::string_view) const override { return true; }
    void transmettre(std::string_view, std::string_view) override
    {
        throw std::runtime_error("Échec simulé");
    }
};

void verifierModes()
{
    const std::array deux{uin::Note{10}, uin::Note{15}};
    const std::array trois{uin::Note{12}, uin::Note{14}, uin::Note{16}};
    const uin::ControleContinuEtExamen controle{0.4};
    const uin::MoyenneDesDevoirs devoirs{3};
    const uin::ExamenSeul examen;
    verifier(std::abs(controle.noteFinale(deux).valeur() - 13.0) < 1e-9);
    const std::array maximales{uin::Note{20}, uin::Note{20}};
    verifier(uin::ControleContinuEtExamen{0.19}.noteFinale(maximales).valeur() == 20);
    verifier(devoirs.noteFinale(trois).valeur() == 14.0);
    verifier(examen.noteFinale(std::span{deux}.first(1)).valeur() == 10.0);
    verifier(controle.libelleEpreuve(0) == "Contrôle continu" &&
             devoirs.libelleEpreuve(2) == "Devoir 3");
    const auto copie = controle.cloner();
    verifier(std::abs(copie->noteFinale(deux).valeur() - 13.0) < 1e-9);
    verifierRefus([&] { static_cast<void>(controle.noteFinale(trois)); });
    verifierRefus([] { static_cast<void>(uin::ControleContinuEtExamen{1.0}); });
    verifierRefus([] { static_cast<void>(uin::MoyenneDesDevoirs{1}); });
}

void verifierNotifications()
{
    NotificateurSMS sms;
    verifierRefus([&] { sms.envoyer("90123456", "Résultats"); });
    verifierRefus([&] { sms.envoyer("+22790123456", ""); });
    verifier(sms.nombreEnvois() == 0);
    sms.envoyer("+22790123456", "Résultats");
    verifier(sms.nombreEnvois() == 1);
    const Notificateur* canal = &sms;
    verifier(dynamic_cast<const AvecAccuseReception*>(canal) == nullptr);
    NotificateurCourriel courriel;
    verifier(!courriel.accuseRecu(""));
    courriel.envoyer("a@uin.ne", "Résultats");
    canal = &courriel;
    const auto* suivi = dynamic_cast<const AvecAccuseReception*>(canal);
    verifier(suivi != nullptr && suivi->accuseRecu("a@uin.ne") && !suivi->accuseRecu("b@uin.ne"));
    verifierRefus([&] { courriel.envoyer("a@uin", "Résultats"); });
    EchecTransmission echec;
    bool erreur{false};
    try {
        echec.envoyer("destinataire", "Message");
    } catch (const std::runtime_error&) {
        erreur = true;
    }
    verifier(erreur && echec.nombreEnvois() == 0);
}

} // namespace

int main()
{
    verifierModes();
    verifierNotifications();
    std::println("Vérifications du TP13 réussies.");
}
