#include <optional>
#include <print>
#include <string>
#include <utility>

namespace diamant {

class Personne {
  public:
    explicit Personne(std::string nom) : nom_{std::move(nom)}
    {
        std::println(" Personne({})", nom_);
    }
    [[nodiscard]] const std::string& nom() const { return nom_; }

  private:
    std::string nom_;
};

class Etudiant : public Personne {
  public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)}
    {
        std::println(" Etudiant({})", matricule_);
    }

  private:
    std::string matricule_;
};

class Employe : public Personne {
  public:
    Employe(std::string nom, long long indemnite) : Personne{std::move(nom)}, indemnite_{indemnite}
    {
        std::println(" Employe({} F)", indemnite_);
    }

  private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
  public:
    Moniteur(const std::string& nom, std::string matricule, long long indemnite, std::string ue)
        : Etudiant{nom, std::move(matricule)}, Employe{nom, indemnite}, ue_{std::move(ue)}
    {
        std::println(" Moniteur({})", ue_);
    }

  private:
    std::string ue_;
};

} // namespace diamant

namespace virtuel {

class Etudiant : public virtual diamant::Personne {
  public:
    explicit Etudiant(std::string nom) : Personne{std::move(nom)} { std::println(" Etudiant"); }
};

class Employe : public virtual diamant::Personne {
  public:
    explicit Employe(std::string nom) : Personne{std::move(nom)} { std::println(" Employe"); }
};

class Moniteur : public Etudiant, public Employe {
  public:
    explicit Moniteur(const std::string& nom) : Personne{nom}, Etudiant{nom}, Employe{nom}
    {
        std::println(" Moniteur");
    }
};

} // namespace virtuel

namespace composition {

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Etudiant : public diamant::Personne {
  public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)}, matricule_{std::move(matricule)}
    {
    }
    void signerContrat(ContratMonitorat contrat) { monitorat_ = std::move(contrat); }
    void terminerContrat() { monitorat_.reset(); }
    [[nodiscard]] bool estMoniteur() const { return monitorat_.has_value(); }
    [[nodiscard]] const std::optional<ContratMonitorat>& monitorat() const { return monitorat_; }

  private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

} // namespace composition

int main()
{
    std::println("Diamant sans héritage virtuel");
    const diamant::Moniteur moniteur{"Garba", "UIN-2026-042", 45'000, "INF201"};
    std::println("sizeof(Moniteur) = {}", sizeof(moniteur));
    // moniteur.nom() serait ambigu. Chaque chemin possède sa propre Personne.
    std::println("Nom par la branche étudiant : {}",
                 static_cast<const diamant::Etudiant&>(moniteur).nom());

    std::println("\nDiamant avec héritage virtuel");
    const virtuel::Moniteur partage{"Garba"};
    std::println("Nom partagé : {}, taille = {}", partage.nom(), sizeof(partage));

    std::println("\nComposition");
    composition::Etudiant etudiant{"Garba", "UIN-2026-042"};
    etudiant.signerContrat({.indemnite = 45'000, .ueEncadree = "INF201"});
    if (etudiant.estMoniteur()) {
        std::println("{} encadre {} pour {} F", etudiant.nom(), etudiant.monitorat()->ueEncadree,
                     etudiant.monitorat()->indemnite);
    }
    etudiant.terminerContrat();
    std::println("Contrat actif : {}", etudiant.estMoniteur());
}
