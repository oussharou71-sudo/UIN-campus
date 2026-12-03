#pragma once

#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <string>
#include <utility>
#include <vector>

namespace uin {

struct ResultatUE {
    ResultatUE(UE unite, Note resultat) : ue{std::move(unite)}, note{resultat} {}

    UE ue;
    Note note;
};

class Etudiant {
  public:
    Etudiant(std::string matricule, std::string nom, std::string prenom);

    [[nodiscard]] const std::string& matricule() const { return matricule_; }
    [[nodiscard]] const std::string& nom() const { return nom_; }
    [[nodiscard]] const std::string& prenom() const { return prenom_; }
    [[nodiscard]] std::string nomComplet() const;

    void enregistrerResultat(const UE& ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }
    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] Mention mention() const;

  private:
    std::string matricule_;
    std::string nom_;
    std::string prenom_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
