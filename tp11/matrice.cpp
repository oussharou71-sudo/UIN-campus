#include "matrice.hpp"

#include <format>
#include <ostream>
#include <stdexcept>

namespace {

std::size_t tailleMatrice(std::size_t lignes, std::size_t colonnes)
{
    const auto maximum = std::vector<double>{}.max_size();
    if (colonnes != 0 && lignes > maximum / colonnes) {
        throw std::length_error("Matrice : dimensions trop grandes");
    }
    return lignes * colonnes;
}

} // namespace

Matrice::Matrice(std::size_t lignes, std::size_t colonnes, double valeur)
    : lignes_{lignes}, colonnes_{colonnes}, valeurs_(tailleMatrice(lignes, colonnes), valeur)
{
}

Matrice::Matrice(std::initializer_list<std::initializer_list<double>> lignes)
    : lignes_{lignes.size()}, colonnes_{lignes.size() == 0 ? 0 : lignes.begin()->size()}
{
    for (const auto& ligne : lignes) {
        if (ligne.size() != colonnes_) {
            throw std::invalid_argument(
                "Matrice : toutes les lignes doivent avoir la même longueur");
        }
    }
    valeurs_.reserve(tailleMatrice(lignes_, colonnes_));
    for (const auto& ligne : lignes) {
        valeurs_.insert(valeurs_.end(), ligne.begin(), ligne.end());
    }
}

void Matrice::verifierMemesDimensions(const Matrice& autre) const
{
    if (lignes_ != autre.lignes_ || colonnes_ != autre.colonnes_) {
        throw std::invalid_argument(
            std::format("Matrice : dimensions incompatibles ({}x{} et {}x{})", lignes_, colonnes_,
                        autre.lignes_, autre.colonnes_));
    }
}

Matrice& Matrice::operator+=(const Matrice& autre)
{
    verifierMemesDimensions(autre);
    for (std::size_t i{0}; i < valeurs_.size(); ++i) {
        valeurs_[i] += autre.valeurs_[i];
    }
    return *this;
}

Matrice& Matrice::operator-=(const Matrice& autre)
{
    verifierMemesDimensions(autre);
    for (std::size_t i{0}; i < valeurs_.size(); ++i) {
        valeurs_[i] -= autre.valeurs_[i];
    }
    return *this;
}

Matrice& Matrice::operator*=(double k)
{
    for (double& valeur : valeurs_) {
        valeur *= k;
    }
    return *this;
}

Matrice operator*(const Matrice& a, const Matrice& b)
{
    if (a.colonnes_ != b.lignes_) {
        throw std::invalid_argument(std::format("Produit impossible : {}x{} par {}x{}", a.lignes_,
                                                a.colonnes_, b.lignes_, b.colonnes_));
    }
    Matrice resultat(a.lignes_, b.colonnes_);
    for (std::size_t i{0}; i < a.lignes_; ++i) {
        for (std::size_t j{0}; j < b.colonnes_; ++j) {
            double somme{0.0};
            for (std::size_t k{0}; k < a.colonnes_; ++k) {
                somme += a(i, k) * b(k, j);
            }
            resultat(i, j) = somme;
        }
    }
    return resultat;
}

Matrice Matrice::transposee() const
{
    Matrice resultat(colonnes_, lignes_);
    for (std::size_t i{0}; i < lignes_; ++i) {
        for (std::size_t j{0}; j < colonnes_; ++j) {
            resultat(j, i) = (*this)(i, j);
        }
    }
    return resultat;
}

std::ostream& operator<<(std::ostream& flux, const Matrice& m)
{
    for (std::size_t i{0}; i < m.lignes_; ++i) {
        for (std::size_t j{0}; j < m.colonnes_; ++j) {
            flux << std::format("{:8.2f}", m(i, j));
        }
        flux << '\n';
    }
    return flux;
}
