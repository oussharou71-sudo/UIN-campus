#include "uincampus/calculs.hpp"

#include <array>
#include <print>

int main()
{
    const std::array notes{12.0, 15.0};
    std::println("Moyenne : {:.2f}", uin::moyenne(notes));
    std::println("Arrondi : {:.2f}", uin::arrondir(13.456));
}
