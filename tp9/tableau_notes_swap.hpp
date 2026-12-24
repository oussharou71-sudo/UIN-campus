#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <utility>

// Variante pédagogique de TableauNotes avec affectation par copie et échange.
class TableauNotesSwap {
  public:
    explicit TableauNotesSwap(std::size_t taille)
        : donnees_{taille == 0 ? nullptr : new double[taille]{}}, taille_{taille}
    {
    }

    ~TableauNotesSwap() { delete[] donnees_; }

    TableauNotesSwap(const TableauNotesSwap& autre) : TableauNotesSwap(autre.taille_)
    {
        if (taille_ != 0) {
            std::copy_n(autre.donnees_, taille_, donnees_);
        }
    }

    TableauNotesSwap(TableauNotesSwap&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)}, taille_{std::exchange(autre.taille_, 0)}
    {
    }

    TableauNotesSwap& operator=(TableauNotesSwap autre) noexcept
    {
        swap(*this, autre);
        return *this;
    }

    friend void swap(TableauNotesSwap& a, TableauNotesSwap& b) noexcept
    {
        using std::swap;
        swap(a.donnees_, b.donnees_);
        swap(a.taille_, b.taille_);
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
