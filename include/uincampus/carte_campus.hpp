#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

enum class TypeOperation : std::uint8_t { Recharge, Paiement };

struct Operation {
    TypeOperation type;
    std::int64_t montant;
    std::string libelle;
    std::int64_t soldeApres;
};

class CarteCampus {
  public:
    CarteCampus(std::string numero, std::string matricule);

    [[nodiscard]] const std::string& numero() const { return numero_; }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }
    [[nodiscard]] std::int64_t solde() const { return solde_; }
    [[nodiscard]] bool estBloquee() const { return bloquee_; }
    [[nodiscard]] const std::vector<Operation>& historique() const { return historique_; }

    void recharger(std::int64_t montant);
    [[nodiscard]] bool payer(std::int64_t montant, std::string_view libelle);
    void bloquer() { bloquee_ = true; }
    void debloquer() { bloquee_ = false; }

  private:
    void verifierOperationPossible(std::int64_t montant) const;

    std::string numero_;
    std::string matricule_;
    std::int64_t solde_{0};
    bool bloquee_{false};
    std::vector<Operation> historique_;
};

} // namespace uin
