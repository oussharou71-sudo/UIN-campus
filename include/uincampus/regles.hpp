#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace uin {

inline constexpr double noteMin{0.0};
inline constexpr double noteMax{20.0};
inline constexpr double seuilValidation{10.0};

enum class Mention : std::uint8_t { Ajourne, Passable, AssezBien, Bien, TresBien };

inline constexpr std::array seuilsMentions{10.0, 12.0, 14.0, 16.0};
static_assert(seuilsMentions.size() == 4);
static_assert(seuilsMentions[0] == seuilValidation);

constexpr bool estNoteValide(double note)
{
    return note >= noteMin && note <= noteMax;
}

[[nodiscard]] Mention mentionPour(double moyenne);
[[nodiscard]] std::string_view libelle(Mention mention);

} // namespace uin
