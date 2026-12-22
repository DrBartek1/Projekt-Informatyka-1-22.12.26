#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "paletka.h"

class Pilka {
private:
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    sf::CircleShape shape;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float rad) {
        x = startX;
        y = startY;
        vx = startVx;
        vy = startVy;
        radius = rad;
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() { vx = -vx; }
    void bounceY() { vy = -vy; }

    // zmienia sama predkosc bez psucia kierunku lotu (do stref +-20%)
    void setSpeed(float newSpeed) {
        float cur = std::sqrt(vx * vx + vy * vy);
        if (cur > 0.0001f && newSpeed > 0.f) {
            float factor = newSpeed / cur;
            vx = vx * factor;
            vy = vy * factor;
        }
    }

    // zmiana koloru i ramki jak pilka ma strzale albo bombe
    void setWyglad(sf::Color fill, sf::Color outline = sf::Color::Transparent, float outlineThickness = 0.f) {
        shape.setFillColor(fill);
        shape.setOutlineColor(outline);
        shape.setOutlineThickness(outlineThickness);
    }

    // height tu nie potrzebujemy bo dolna sciane sprawdza Game (strata zycia)
    void collideWalls(float width, float /*height*/) {
        if (x - radius <= 0.f) {
            x = radius;
            if (vx < 0.f) bounceX();
        } else if (x + radius >= width) {
            x = width - radius;
            if (vx > 0.f) bounceX();
        }

        if (y - radius <= 0.f) {
            y = radius;
            if (vy < 0.f) bounceY();
        }

        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p) {
        float cx = p.getX();
        float cy = p.getArcCenterY();
        float R = p.getPromienLuku();
        float maxKat = p.getMaxKatRad();

        float dx = x - cx;
        float dy = y - cy;
        // kat od pionu w gore: 0 to srodek paletki, minus to lewa, plus to prawa
        float kat = std::atan2(dx, -dy);

        float nx = 0.f;
        float ny = -1.f;
        float contactX = cx;
        float contactY = cy - R;

        if (std::abs(kat) <= maxKat) {
            float dist = std::sqrt(dx * dx + dy * dy);
            if (dist > R + radius || dist < 0.00001f || y > p.getArcEdgeY() + 2.f) {
                return false;
            }
            nx = dx / dist;
            ny = dy / dist;
            contactX = cx + R * nx;
            contactY = cy + R * ny;
        } else {
            // jak pilka zahaczy o sam rog paletki to ograniczamy kat do brzegu
            float katClamped = kat;
            if (katClamped < -maxKat) katClamped = -maxKat;
            if (katClamped > maxKat) katClamped = maxKat;

            float qx = cx + R * std::sin(katClamped);
            float qy = cy - R * std::cos(katClamped);
            float mx = x - qx;
            float my = y - qy;
            float dist = std::sqrt(mx * mx + my * my);
            if (dist > radius || dist < 0.00001f || y > p.getArcEdgeY() + 2.f) {
                return false;
            }
            nx = mx / dist;
            ny = my / dist;
            if (ny >= -0.05f) {
                return false;
            }
            contactX = qx;
            contactY = qy;
        }

        // odbijamy tylko jesli pilka faktycznie leci w strone paletki
        float dot = vx * nx + vy * ny;
        if (dot >= 0.f) {
            return false;
        }

        // wzor na odbicie od krzywej: v' = v - 2*(v.n)*n
        float speed = std::sqrt(vx * vx + vy * vy);
        vx = vx - 2.f * dot * nx;
        vy = vy - 2.f * dot * ny;

        // jak odbila by sie prawie poziomo albo w dol to poprawiamy zeby dalo sie grac
        float minVyRatio = 0.25f;
        if (vy > -minVyRatio * speed) {
            float signX = 1.f;
            if (vx < 0.f) signX = -1.f;
            vy = -minVyRatio * speed;
            float podPierw = speed * speed - vy * vy;
            if (podPierw < 0.f) podPierw = 0.f;
            vx = signX * std::sqrt(podPierw);
        }

        // wypychamy pilke nad paletke zeby sie do niej nie przykleila
        x = contactX + nx * radius;
        y = contactY + ny * radius;
        shape.setPosition({x, y});
        return true;
    }

    void reset(sf::Vector2f pos, sf::Vector2f vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition({x, y});
    }

    bool isBelowBottom(float height) const {
        return (y - radius) > height;
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
    sf::Vector2f getPosition() const { return {x, y}; }
    sf::Vector2f getVelocity() const { return {vx, vy}; }

    // liczymy recznie z promienia zeby obwodka strzaly/bomby nie powiekszala hitboxa
    sf::FloatRect getGlobalBounds() const {
        return sf::FloatRect({x - radius, y - radius}, {radius * 2.f, radius * 2.f});
    }
};
