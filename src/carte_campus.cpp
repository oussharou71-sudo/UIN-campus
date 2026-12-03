#include "uincampus/carte_campus.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

namespace uin {

CarteCampus::CarteCampus(std::string numero, std::string matricule)
    : numero_{std::move(numero)}, matricule_{std::move(matricule)}
{
    if (numero_.empty() || matricule_.empty()) {
        throw std::invalid_argument("CarteCampus : numéro et matricule obligatoires");
    }
}

void CarteCampus::verifierOperationPossible(std::int64_t montant) const
{
    if (montant <= 0) {
        throw std::invalid_argument("CarteCampus : le montant doit être strictement positif");
    }
    if (bloquee_) {
        throw std::logic_error("CarteCampus : la carte est bloquée");
    }
}

void CarteCampus::recharger(std::int64_t montant)
{
    verifierOperationPossible(montant);
    if (montant > std::numeric_limits<std::int64_t>::max() - solde_) {
        throw std::overflow_error("CarteCampus : solde maximal dépassé");
    }
    const std::int64_t nouveauSolde = solde_ + montant;
    historique_.push_back({TypeOperation::Recharge, montant, "Recharge", nouveauSolde});
    solde_ = nouveauSolde;
}

bool CarteCampus::payer(std::int64_t montant, std::string_view libelle)
{
    verifierOperationPossible(montant);
    if (montant > solde_) {
        return false;
    }
    const std::int64_t nouveauSolde = solde_ - montant;
    historique_.push_back({TypeOperation::Paiement, montant, std::string{libelle}, nouveauSolde});
    solde_ = nouveauSolde;
    return true;
}

} // namespace uin
