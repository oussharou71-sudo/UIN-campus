#pragma once

#include <chrono>

class Chronometre {
  public:
    Chronometre() : debut_{std::chrono::steady_clock::now()} {}

    [[nodiscard]] double millisecondes() const
    {
        return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - debut_)
            .count();
    }

  private:
    std::chrono::steady_clock::time_point debut_;
};
