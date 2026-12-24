#pragma once

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iosfwd>
#include <vector>

class Matrice {
  public:
    Matrice(std::size_t lignes, std::size_t colonnes, double valeur = 0.0);
    Matrice(std::initializer_list<std::initializer_list<double>> lignes);

    [[nodiscard]] std::size_t lignes() const { return lignes_; }
    [[nodiscard]] std::size_t colonnes() const { return colonnes_; }

    double& operator()(std::size_t i, std::size_t j)
    {
        assert(i < lignes_ && j < colonnes_ && "Matrice : indice hors limites");
        return valeurs_[i * colonnes_ + j];
    }
    const double& operator()(std::size_t i, std::size_t j) const
    {
        assert(i < lignes_ && j < colonnes_ && "Matrice : indice hors limites");
        return valeurs_[i * colonnes_ + j];
    }
#if defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202110L
    double& operator[](std::size_t i, std::size_t j) { return (*this)(i, j); }
    const double& operator[](std::size_t i, std::size_t j) const { return (*this)(i, j); }
#endif

    Matrice& operator+=(const Matrice& autre);
    Matrice& operator-=(const Matrice& autre);
    Matrice& operator*=(double k);
    [[nodiscard]] Matrice transposee() const;

    friend Matrice operator+(Matrice a, const Matrice& b)
    {
        a += b;
        return a;
    }
    friend Matrice operator-(Matrice a, const Matrice& b)
    {
        a -= b;
        return a;
    }
    friend Matrice operator*(Matrice m, double k)
    {
        m *= k;
        return m;
    }
    friend Matrice operator*(double k, Matrice m)
    {
        m *= k;
        return m;
    }
    friend Matrice operator*(const Matrice& a, const Matrice& b);
    friend bool operator==(const Matrice&, const Matrice&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Matrice& m);

  private:
    void verifierMemesDimensions(const Matrice& autre) const;
    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<double> valeurs_;
};
