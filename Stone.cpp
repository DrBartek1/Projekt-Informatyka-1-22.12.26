#include "Stone.h"

// kolory zalezne od HP (0=brak, 1=czerwony, 2=zolty, 3=niebieski)
const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};
