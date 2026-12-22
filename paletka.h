#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstddef>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    float m_bazowyMaxKatRad; // kat na brzegu dla normalnej szerokosci (w radianach)
    float m_maxKatRad;       // aktualny kat na brzegu luku
    float m_promienLuku;     // promien okregu z ktorego wycinamy gorna krawedz
    float m_wysokoscLuku;    // jak wysoko wystaje srodek nad boki
    bool m_wyrozniona = false;
    sf::ConvexShape shape;

    void przeliczLuk() {
        float polowa = szerokosc / 2.f;
        m_maxKatRad = m_bazowyMaxKatRad;
        m_promienLuku = polowa / std::sin(m_maxKatRad);
        m_wysokoscLuku = m_promienLuku * (1.f - std::cos(m_maxKatRad));

        // jak paletka zrobi sie 2x szersza to przy 25 stopniach luk bylby za gleboki
        // i by sie caly ksztalt popsul, wiec ograniczam go do 70% wysokosci
        float maxWys = wysokosc * 0.70f;
        if (m_wysokoscLuku > maxWys) {
            m_wysokoscLuku = maxWys;
            m_promienLuku = (polowa * polowa + m_wysokoscLuku * m_wysokoscLuku) / (2.f * m_wysokoscLuku);
            float stosunek = polowa / m_promienLuku;
            if (stosunek > 1.f) stosunek = 1.f;
            if (stosunek < 0.f) stosunek = 0.f;
            m_maxKatRad = std::asin(stosunek);
        }
    }

    void zbudujKsztalt() {
        int liczbaSegmentow = 24;
        float yTop = -wysokosc / 2.f;
        float yBot = wysokosc / 2.f;
        float cyLocal = yTop + m_promienLuku;

        // 25 punktow na gorze (luk) + 2 rogi na dole
        shape.setPointCount((std::size_t)(liczbaSegmentow + 3));
        for (int i = 0; i <= liczbaSegmentow; i++) {
            float t = (float)i / (float)liczbaSegmentow;
            float kat = -m_maxKatRad + 2.f * m_maxKatRad * t;
            float px = m_promienLuku * std::sin(kat);
            float py = cyLocal - m_promienLuku * std::cos(kat);
            shape.setPoint((std::size_t)i, {px, py});
        }

        // dolne rogi paletki
        shape.setPoint((std::size_t)(liczbaSegmentow + 1), {szerokosc / 2.f, yBot});
        shape.setPoint((std::size_t)(liczbaSegmentow + 2), {-szerokosc / 2.f, yBot});

        shape.setOrigin({0.f, 0.f});
        shape.setPosition({x, y});
        aktualizujKolor();
    }

    void aktualizujKolor() {
        if (m_wyrozniona) {
            // jak jest bonus 2x to robimy jasniejsza z zolta ramka
            shape.setFillColor(sf::Color(30, 145, 255));
            shape.setOutlineThickness(1.5f);
            shape.setOutlineColor(sf::Color(255, 230, 100));
        } else {
            shape.setFillColor(sf::Color::Blue);
            shape.setOutlineThickness(1.f);
            shape.setOutlineColor(sf::Color(120, 190, 255));
        }
    }

public:
    Paletka(float startX, float startY, float szer, float wys, float pred, float maxKatStopnie = 25.f) {
        const float PI = 3.14159265f;
        x = startX;
        y = startY;
        szerokosc = szer;
        wysokosc = wys;
        predkosc = pred;
        m_bazowyMaxKatRad = maxKatStopnie * PI / 180.f;
        m_maxKatRad = m_bazowyMaxKatRad;
        m_promienLuku = 1.f;
        m_wysokoscLuku = 0.f;
        przeliczLuk();
        zbudujKsztalt();
    }

    void moveLeft() {
        x -= predkosc;
        shape.setPosition({x, y});
    }

    void moveRight() {
        x += predkosc;
        shape.setPosition({x, y});
    }

    // zeby paletka nie wyjechala poza ekran
    void clampToBounds(float width) {
        float halfW = szerokosc / 2.f;
        if (x - halfW < 0.f) {
            x = halfW;
        } else if (x + halfW > width) {
            x = width - halfW;
        }
        shape.setPosition({x, y});
    }

    void setPosition(sf::Vector2f pos) {
        x = pos.x;
        y = pos.y;
        shape.setPosition({x, y});
    }

    void setSzerokosc(float nowaSzerokosc) {
        if (nowaSzerokosc <= 0.f) {
            return;
        }
        if (std::abs(nowaSzerokosc - szerokosc) < 0.001f) {
            return;
        }
        szerokosc = nowaSzerokosc;
        przeliczLuk();
        zbudujKsztalt();
    }

    void setWyrozniona(bool aktywna) {
        m_wyrozniona = aktywna;
        aktualizujKolor();
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
    sf::Vector2f getPosition() const { return {x, y}; }

    float getPromienLuku() const { return m_promienLuku; }
    float getMaxKatRad() const { return m_maxKatRad; }
    float getWysokoscLuku() const { return m_wysokoscLuku; }
    float getArcCenterY() const { return (y - wysokosc / 2.f) + m_promienLuku; }
    float getArcEdgeY() const { return (y - wysokosc / 2.f) + m_wysokoscLuku; }
};
