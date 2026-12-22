#include "Menu.h"

sf::String Menu::zamienNaUtf8(const std::string& tekst) {
    // zeby polskie znaki nie wykrzaczyly sie w SFML
    return sf::String::fromUtf8(tekst.begin(), tekst.end());
}

void Menu::wysrodkujTekst(sf::Text& text) {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});
}

Menu::Menu(const sf::Font& font, float width, float height)
    : m_tytul(font, "ARKANOID+", 46u),
      m_podpowiedz(font, "Strzalki Gora/Dol - wybor   |   Enter - zatwierdz", 15u) {
    m_tytul.setFillColor(sf::Color::Cyan);
    wysrodkujTekst(m_tytul);
    m_tytul.setPosition({width / 2.f, height * 0.20f});

    m_podpowiedz.setFillColor(sf::Color(180, 180, 180));
    wysrodkujTekst(m_podpowiedz);
    m_podpowiedz.setPosition({width / 2.f, height * 0.90f});

    std::string etykiety[MAX_LICZBA_POZIOMOW] = {
        "Nowa gra",
        "Wczytaj grę",
        "Wyniki",
        "Wyjście"
    };

    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) {
        sf::Text opcja(font, zamienNaUtf8(etykiety[i]), 26u);
        wysrodkujTekst(opcja);
        opcja.setPosition({width / 2.f, height * 0.42f + (float)i * 48.f});
        m_opcje.push_back(opcja);
    }

    aktualizujWyglad();
}

void Menu::aktualizujWyglad() {
    for (int i = 0; i < (int)m_opcje.size(); i++) {
        if (i == m_selectedItem) {
            m_opcje[i].setFillColor(sf::Color::Yellow);
            m_opcje[i].setScale({1.12f, 1.12f});
        } else {
            m_opcje[i].setFillColor(sf::Color::White);
            m_opcje[i].setScale({1.f, 1.f});
        }
    }
}

void Menu::przesunG() {
    m_selectedItem = m_selectedItem - 1;
    if (m_selectedItem < 0) {
        m_selectedItem = MAX_LICZBA_POZIOMOW - 1;
    }
    aktualizujWyglad();
}

void Menu::przesunD() {
    m_selectedItem = m_selectedItem + 1;
    if (m_selectedItem >= MAX_LICZBA_POZIOMOW) {
        m_selectedItem = 0;
    }
    aktualizujWyglad();
}

void Menu::draw(sf::RenderTarget& target) const {
    target.draw(m_tytul);
    for (int i = 0; i < (int)m_opcje.size(); i++) {
        target.draw(m_opcje[i]);
    }
    target.draw(m_podpowiedz);
}
