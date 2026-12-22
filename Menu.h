#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Menu {
public:
    static constexpr int MAX_LICZBA_POZIOMOW = 4;

private:
    int m_selectedItem = 0;
    sf::Text m_tytul;
    sf::Text m_podpowiedz;
    std::vector<sf::Text> m_opcje;

    void aktualizujWyglad();
    void wysrodkujTekst(sf::Text& text);
    sf::String zamienNaUtf8(const std::string& tekst);

public:
    Menu(const sf::Font& font, float width, float height);

    void przesunG();
    void przesunD();
    int getSelectedItem() const { return m_selectedItem; }
    void draw(sf::RenderTarget& target) const;
};
