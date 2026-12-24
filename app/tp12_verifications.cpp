#include "uincampus/uincampus.hpp"

#include <print>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

static_assert(!std::is_constructible_v<uin::Personne, uin::EtatCivil>);
static_assert(!std::is_constructible_v<uin::Personne, const uin::Etudiant&>);
static_assert(std::is_final_v<uin::Administratif>);
static_assert(std::is_nothrow_move_constructible_v<uin::Etudiant>);

namespace {

void verifier(bool condition)
{
    if (!condition) {
        throw std::runtime_error("Échec d'une vérification du TP12");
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

} // namespace

int main()
{
    const uin::EtatCivil civil{.nom = "Garba", .prenom = "Ibrahim"};
    const std::pair<uin::Grade, std::string> grades[]{
        {uin::Grade::Assistant, "Ibrahim Garba"},
        {uin::Grade::MaitreAssistant, "Dr Ibrahim Garba"},
        {uin::Grade::MaitreDeConferences, "Dr Ibrahim Garba"},
        {uin::Grade::Professeur, "Pr Ibrahim Garba"},
    };
    for (const auto& [grade, nom] : grades) {
        uin::Enseignant enseignant{civil, grade, "Informatique"};
        verifier(enseignant.nomComplet() == nom);
        const uin::Personne& personne = enseignant;
        verifier(personne.nomComplet() == nom && personne.statut() == "Enseignant");
        enseignant.attribuerUE("INF201");
        enseignant.attribuerUE("INF201");
        verifier(enseignant.assure("INF201") && enseignant.uesAssurees().size() == 1);
    }
    verifierRefus([&] { static_cast<void>(uin::Enseignant{civil, uin::Grade::Assistant, " "}); });
    verifierRefus([&] { static_cast<void>(uin::Administratif{civil, "Scolarité", ""}); });
    verifierRefus([] {
        static_cast<void>(uin::Administratif{{.nom = " ", .prenom = "A"}, "Scolarité", "Agent"});
    });
    const uin::Etudiant etudiant{
        {.matricule = uin::Matricule{"UIN-2026-001"}, .nom = "Garba", .prenom = "Amina"}};
    verifier(etudiant.nomComplet() == "Amina Garba");
    std::println("Vérifications du TP12 réussies.");
}
