#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>

// Exemple pédagogique de propriété directe d'un tableau dynamique.
class TableauNotes {
  public:
    explicit TableauNotes(std::size_t taille)
        : donnees_{taille == 0 ? nullptr : new double[taille]{}}, taille_{taille}
    {
    }

    ~TableauNotes() { delete[] donnees_; }

    TableauNotes(const TableauNotes& autre) : TableauNotes(autre.taille_)
    {
        if (taille_ != 0) {
            std::copy_n(autre.donnees_, taille_, donnees_);
        }
    }

    TableauNotes& operator=(const TableauNotes& autre)
    {
        if (this != &autre) {
            // Préparer la copie avant de libérer le tableau actuel.
            double* nouveau = autre.taille_ == 0 ? nullptr : new double[autre.taille_];
            if (autre.taille_ != 0) {
                std::copy_n(autre.donnees_, autre.taille_, nouveau);
            }
            delete[] donnees_;
            donnees_ = nouveau;
            taille_ = autre.taille_;
        }
        return *this;
    }

    TableauNotes(TableauNotes&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)}, taille_{std::exchange(autre.taille_, 0)}
    {
    }

    TableauNotes& operator=(TableauNotes&& autre) noexcept
    {
        if (this != &autre) {
            delete[] donnees_;
            donnees_ = std::exchange(autre.donnees_, nullptr);
            taille_ = std::exchange(autre.taille_, 0);
        }
        return *this;
    }

    [[nodiscard]] std::size_t taille() const { return taille_; }
    double& operator[](std::size_t i)
    {
        assert(i < taille_);
        return donnees_[i];
    }
    const double& operator[](std::size_t i) const
    {
        assert(i < taille_);
        return donnees_[i];
    }

  private:
    double* donnees_;
    std::size_t taille_;
};
