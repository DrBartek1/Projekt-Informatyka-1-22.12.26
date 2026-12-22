#pragma once
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape {
private:
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L) {
        if (L > 0) {
            m_punktyZycia = L;
            m_jestZniszczony = false;
        } else {
            m_punktyZycia = 0;
            m_jestZniszczony = true;
        }
        this->setPosition(startPos);
        this->setSize(rozmiar);
        this->setOutlineThickness(2.f);
        this->setOutlineColor(sf::Color::Black);
        aktualizujKolor();
    }

    void trafienie(int obrazenia = 1) {
        if (m_jestZniszczony || obrazenia <= 0) return;

        m_punktyZycia -= obrazenia;
        if (m_punktyZycia <= 0) {
            m_punktyZycia = 0;
            m_jestZniszczony = true;
        }
        aktualizujKolor();
    }

    void aktualizujKolor() {
        if (m_punktyZycia >= 0 && m_punktyZycia < 4) {
            this->setFillColor(m_colorLUT[m_punktyZycia]);
        } else {
            this->setFillColor(m_colorLUT[3]);
        }
    }

    int getHP() const { return m_punktyZycia; }
    bool isDestroyed() const { return m_jestZniszczony; }

    void draw(sf::RenderTarget& target) const {
        if (!m_jestZniszczony) {
            target.draw(*this);
        }
    }
};
