#include "../tp9/chronometre.hpp"
#include "../tp9/tableau_notes.hpp"
#include "../tp9/tableau_notes_swap.hpp"
#include "uincampus/uincampus.hpp"

#include <cstddef>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotesSwap>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotesSwap>);

// Même ressource, avec un déplacement qui peut lever une exception.
class TableauSansNoexcept {
  public:
    explicit TableauSansNoexcept(std::size_t taille) : notes_{taille} {}
    TableauSansNoexcept(const TableauSansNoexcept&) = default;
    TableauSansNoexcept(TableauSansNoexcept&& autre) noexcept(false)
        : notes_{std::move(autre.notes_)}
    {
    }
    double& operator[](std::size_t i) { return notes_[i]; }

  private:
    TableauNotes notes_;
};

// Déclarer la copie empêche la génération implicite du déplacement.
class TableauCopieSeule {
  public:
    explicit TableauCopieSeule(std::size_t taille) : notes_{taille} {}
    TableauCopieSeule(const TableauCopieSeule&) = default;
    TableauCopieSeule& operator=(const TableauCopieSeule&) = default;
    double& operator[](std::size_t i) { return notes_[i]; }

  private:
    TableauNotes notes_;
};

static_assert(!std::is_nothrow_move_constructible_v<TableauSansNoexcept>);
static_assert(!std::is_nothrow_move_constructible_v<TableauCopieSeule>);

void verifier(bool condition)
{
    if (!condition) {
        throw std::runtime_error("Échec d'une vérification du TP9");
    }
}

template <typename Tableau> void verifierTableau()
{
    Tableau a{3};
    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;
    Tableau b = a;
    b[0] = 20.0;
    verifier(a[0] == 12.0);
    Tableau c{1};
    c = a;
    verifier(c.taille() == 3 && c[2] == 9.0);
    Tableau& alias = c;
    c = alias;
    verifier(c.taille() == 3 && c[2] == 9.0);
    Tableau d{std::move(c)};
    verifier(d.taille() == 3 && c.taille() == 0);
    c = std::move(b);
    verifier(c.taille() == 3 && b.taille() == 0 && c[0] == 20.0);
    Tableau& aliasDeplace = d;
    d = std::move(aliasDeplace);
    verifier(d.taille() == 3 && d[2] == 9.0);
    b = a;
    verifier(b.taille() == 3 && b[1] == 15.0);
    std::vector<Tableau> tableaux;
    for (int i{0}; i < 100; ++i) {
        tableaux.push_back(Tableau{50});
    }
    verifier(tableaux.size() == 100);
}

void verifierPromotion()
{
    const uin::UE maths{"MAT", "Mathématiques", 6};
    uin::Promotion promotion{"B2"};
    for (const auto& [matricule, note] :
         std::vector<std::pair<std::string, double>>{{"A", 12}, {"B", 16}, {"C", 12}}) {
        const std::string numero = matricule == "A" ? "001" : matricule == "B" ? "002" : "003";
        uin::Etudiant etudiant{
            {.matricule = uin::Matricule{"UIN-2026-" + numero}, .nom = "Nom", .prenom = matricule}};
        etudiant.enregistrerResultat(maths, uin::Note{note});
        promotion.inscrire(std::move(etudiant));
    }
    const auto classement = promotion.classement();
    verifier(classement.size() == 3 && classement[0].etudiant->matricule() == "UIN-2026-002" &&
             classement[1].etudiant->matricule() == "UIN-2026-001" &&
             classement[2].etudiant->matricule() == "UIN-2026-003" && classement[0].rang == 1 &&
             classement[1].rang == 2 && classement[2].rang == 2);
    bool doublonRefuse{false};
    try {
        promotion.inscrire(uin::Etudiant{
            {.matricule = uin::Matricule{"UIN-2026-001"}, .nom = "Nom", .prenom = "A"}});
    } catch (const std::invalid_argument&) {
        doublonRefuse = true;
    }
    verifier(doublonRefuse && promotion.effectif() == 3);
    const uin::Etudiant retire = promotion.retirer("UIN-2026-002");
    verifier(retire.matricule() == "UIN-2026-002" && !promotion.estInscrit("UIN-2026-002"));
    bool absentRefuse{false};
    try {
        static_cast<void>(promotion.retirer("UIN-2026-002"));
    } catch (const std::out_of_range&) {
        absentRefuse = true;
    }
    verifier(absentRefuse);
}

template <typename Tableau> void mesurer(std::string_view nom)
{
    Chronometre chrono;
    std::vector<Tableau> tableaux;
    for (int i{0}; i < 1000; ++i) {
        tableaux.push_back(Tableau(10'000));
        tableaux.back()[0] = static_cast<double>(i);
    }
    const double duree = chrono.millisecondes();
    double somme{0.0};
    for (auto& tableau : tableaux) {
        somme += tableau[0];
    }
    std::println("{} : {:.2f} ms ({} tableaux, somme {:.0f})", nom, duree, tableaux.size(), somme);
}

template <bool MouvementSansException> struct Traceur {
    static inline int copies{0};
    static inline int deplacements{0};
    std::string nom;

    explicit Traceur(std::string nomEntree) : nom{std::move(nomEntree)} {}
    Traceur(const Traceur& autre) : nom{autre.nom} { ++copies; }
    Traceur(Traceur&& autre) noexcept(MouvementSansException) : nom{std::move(autre.nom)}
    {
        ++deplacements;
    }
};

template <bool MouvementSansException> void mesurerTraceur(bool emplace, bool reserve)
{
    using Type = Traceur<MouvementSansException>;
    Type::copies = 0;
    Type::deplacements = 0;
    std::vector<Type> objets;
    if (reserve) {
        objets.reserve(3);
    }
    for (const char* nom : {"A", "B", "C"}) {
        if (emplace) {
            objets.emplace_back(nom);
        } else {
            objets.push_back(Type{nom});
        }
    }
    std::println("{} {} : {} copie(s), {} déplacement(s)", emplace ? "emplace_back" : "push_back",
                 reserve ? "avec réserve" : "sans réserve", Type::copies, Type::deplacements);
}

int main(int argc, char* argv[])
{
    verifierTableau<TableauNotes>();
    verifierTableau<TableauNotesSwap>();
    verifierPromotion();
    std::println("Vérifications des tableaux et de la promotion terminées.");
    std::println("\nTraceur avec déplacement noexcept");
    mesurerTraceur<true>(false, false);
    mesurerTraceur<true>(false, true);
    mesurerTraceur<true>(true, false);
    mesurerTraceur<true>(true, true);
    std::println("\nTraceur avec déplacement sans noexcept");
    mesurerTraceur<false>(false, false);
    mesurerTraceur<false>(false, true);
    mesurerTraceur<false>(true, false);
    mesurerTraceur<false>(true, true);

    if (argc > 1 && std::string_view{argv[1]} == "--mesures") {
        mesurer<TableauNotes>("Déplacement noexcept");
        mesurer<TableauSansNoexcept>("Déplacement sans noexcept");
        mesurer<TableauCopieSeule>("Copie seule");
        mesurer<std::vector<double>>("std::vector<double>");
    }
}
