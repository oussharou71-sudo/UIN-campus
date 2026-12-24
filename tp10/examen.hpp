#pragma once

#include <cstddef>
#include <string>

class Examen {
  public:
    struct Creneau {
        int jour;
        int debutMinutes;
        int dureeMinutes;

        [[nodiscard]] constexpr int fin() const { return debutMinutes + dureeMinutes; }
    };

    [[nodiscard]] static Examen planifier(std::string codeUE, std::string salle, Creneau creneau);
    [[nodiscard]] static std::size_t nombrePlanifies() { return nombrePlanifies_; }
    [[nodiscard]] const std::string& codeUE() const { return codeUE_; }
    [[nodiscard]] const std::string& salle() const { return salle_; }
    [[nodiscard]] const Creneau& creneau() const { return creneau_; }

    // Ami caché, trouvé par la recherche dépendante des arguments.
    friend bool seChevauchent(const Examen& a, const Examen& b)
    {
        return a.salle_ == b.salle_ && a.creneau_.jour == b.creneau_.jour &&
               a.creneau_.debutMinutes < b.creneau_.fin() &&
               b.creneau_.debutMinutes < a.creneau_.fin();
    }

  private:
    Examen(std::string codeUE, std::string salle, Creneau creneau);
    inline static std::size_t nombrePlanifies_{0};
    std::string codeUE_;
    std::string salle_;
    Creneau creneau_;
};
