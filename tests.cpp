#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"

bool prawieRowne(float a, float b, float eps = 0.0001f) {
    return std::abs(a - b) < eps;
}

void testPaletka() {
    Paletka p(320.f, 440.f, 100.f, 20.f, 8.f);

    p.moveLeft();
    assert(prawieRowne(p.getX(), 312.f));
    p.moveRight();
    assert(prawieRowne(p.getX(), 320.f));

    p.setPosition({10.f, 440.f});
    p.clampToBounds(640.f);
    assert(prawieRowne(p.getX(), 50.f));

    p.setPosition({635.f, 440.f});
    p.clampToBounds(640.f);
    assert(prawieRowne(p.getX(), 590.f));

    // test poszerzenia 2x (czy luk dalej jest wypukly i nie wyjezdza poza ekran)
    float bazowyKat = p.getMaxKatRad();
    p.setSzerokosc(200.f);
    assert(prawieRowne(p.getSzerokosc(), 200.f));
    assert(p.getWysokoscLuku() <= 20.f * 0.70f + 0.0001f);
    p.setPosition({590.f, 440.f});
    p.clampToBounds(640.f);
    assert(prawieRowne(p.getX(), 540.f));

    // powrot do normalnej szerokosci
    p.setSzerokosc(100.f);
    assert(prawieRowne(p.getMaxKatRad(), bazowyKat));

    p.setPosition({200.f, 300.f});
    assert(prawieRowne(p.getX(), 200.f) && prawieRowne(p.getY(), 300.f));

    std::cout << "[OK] Paletka\n";
}

void testPilka() {
    Pilka b(100.f, 100.f, 4.f, 3.f, 8.f);
    b.move();
    assert(prawieRowne(b.getX(), 104.f) && prawieRowne(b.getY(), 103.f));

    // sprawdzanie zmiany predkosci (strefy +-20%)
    b.setSpeed(6.f);
    assert(prawieRowne(std::sqrt(b.getVx() * b.getVx() + b.getVy() * b.getVy()), 6.f));
    b.setSpeed(4.f);
    assert(prawieRowne(std::sqrt(b.getVx() * b.getVx() + b.getVy() * b.getVy()), 4.f));
    b.setSpeed(5.f);
    assert(prawieRowne(b.getVx(), 4.f) && prawieRowne(b.getVy(), 3.f));

    // czy ramka strzaly/bomby nie zmienia hitboxa
    sf::FloatRect r1 = b.getGlobalBounds();
    b.setWyglad(sf::Color::Cyan, sf::Color::White, 3.f);
    sf::FloatRect r2 = b.getGlobalBounds();
    assert(prawieRowne(r1.size.x, r2.size.x) && prawieRowne(r1.size.y, r2.size.y));

    b.bounceX();
    assert(prawieRowne(b.getVx(), -4.f));
    b.bounceY();
    assert(prawieRowne(b.getVy(), -3.f));

    // lewa i gorna sciana
    b.reset({5.f, 5.f}, {-4.f, -3.f});
    b.collideWalls(640.f, 480.f);
    assert(prawieRowne(b.getX(), 8.f) && prawieRowne(b.getY(), 8.f));
    assert(b.getVx() > 0.f && b.getVy() > 0.f);

    // prawa sciana
    b.reset({638.f, 100.f}, {4.f, 3.f});
    b.collideWalls(640.f, 480.f);
    assert(prawieRowne(b.getX(), 632.f) && b.getVx() < 0.f);

    // wypadniecie dolem
    b.reset({320.f, 490.f}, {0.f, 3.f});
    assert(b.isBelowBottom(480.f));

    // odbicie od paletki
    Paletka p(320.f, 440.f, 100.f, 20.f, 8.f);
    b.reset({320.f, 425.f}, {2.f, 4.f});
    assert(b.collidePaddle(p));
    assert(b.getVy() < 0.f);
    assert(prawieRowne(b.getY(), 422.f));

    // jak juz leci w gore to nie odbija drugi raz
    assert(!b.collidePaddle(p));

    // obok paletki
    b.reset({100.f, 425.f}, {2.f, 4.f});
    assert(!b.collidePaddle(p));

    std::cout << "[OK] Pilka\n";
}

void testOdbicieOptyczne() {
    Paletka p(320.f, 440.f, 100.f, 20.f, 8.f);
    float R = p.getPromienLuku();
    float cy = p.getArcCenterY();
    float katML = -p.getMaxKatRad() / 2.f;
    float nx = std::sin(katML);
    float ny = -std::cos(katML);
    float hx = p.getX() + (R + 5.f) * nx;
    float hy = cy + (R + 5.f) * ny;

    // srodek luku
    Pilka b(320.f, 425.f, 4.f, 4.f, 8.f);
    assert(b.collidePaddle(p));
    assert(prawieRowne(b.getVx(), 4.f) && prawieRowne(b.getVy(), -4.f));

    // lewe zbocze na 100 px
    float inVx1 = -4.f, inVy1 = 4.f;
    float spd = std::sqrt(inVx1 * inVx1 + inVy1 * inVy1);
    b.reset({hx, hy}, {inVx1, inVy1});
    assert(b.collidePaddle(p));
    assert(prawieRowne(std::sqrt(b.getVx() * b.getVx() + b.getVy() * b.getVy()), spd));
    assert(std::abs(b.getVx()) > 4.f && std::abs(b.getVy()) < 4.f);
    float cosIn1 = -(inVx1 * nx + inVy1 * ny) / spd;
    float cosOut1 = (b.getVx() * nx + b.getVy() * ny) / spd;
    assert(prawieRowne(cosIn1, cosOut1));

    // prawe zbocze na poszerzonej paletce 200 px
    p.setSzerokosc(200.f);
    float Rw = p.getPromienLuku();
    float cyw = p.getArcCenterY();
    float katW = p.getMaxKatRad() * 0.5f;
    float nxw = std::sin(katW);
    float nyw = -std::cos(katW);
    float hxw = p.getX() + (Rw + 5.f) * nxw;
    float hyw = cyw + (Rw + 5.f) * nyw;
    b.reset({hxw, hyw}, {0.f, 5.f});
    assert(b.collidePaddle(p));
    assert(prawieRowne(std::sqrt(b.getVx() * b.getVx() + b.getVy() * b.getVy()), 5.f));
    assert(b.getVx() > 0.f && b.getVy() < 0.f);
    float cosInW = -(0.f * nxw + 5.f * nyw) / 5.f;
    float cosOutW = (b.getVx() * nxw + b.getVy() * nyw) / 5.f;
    assert(prawieRowne(cosInW, cosOutW));

    std::cout << "[OK] Odbicie optyczne (100px i 200px)\n";
}

void testStone() {
    Stone s1({10.f, 20.f}, {100.f, 25.f}, 3);
    assert(s1.getHP() == 3);
    assert(!s1.isDestroyed());

    s1.trafienie(0);
    assert(s1.getHP() == 3);

    s1.trafienie(2);
    assert(s1.getHP() == 1 && !s1.isDestroyed());

    s1.trafienie();
    assert(s1.getHP() == 0 && s1.isDestroyed());

    s1.trafienie();
    assert(s1.getHP() == 0 && s1.isDestroyed());

    Stone sZero({0.f, 0.f}, {50.f, 20.f}, 0);
    assert(sZero.getHP() == 0 && sZero.isDestroyed());

    Stone sNeg({0.f, 0.f}, {50.f, 20.f}, -3);
    assert(sNeg.getHP() == 0 && sNeg.isDestroyed());

    std::cout << "[OK] Stone\n";
}

void testGameState() {
    std::string tmpFile = "test_save.txt";
    std::string tmpLegacy = "test_save_legacy.txt";

    Paletka p(250.f, 440.f, 100.f, 20.f, 8.f);
    Pilka b(180.f, 220.f, -3.5f, 4.5f, 8.f);
    std::vector<Stone> bloki;
    bloki.push_back(Stone({0.f, 50.f}, {100.f, 25.f}, 3));
    bloki.push_back(Stone({102.f, 50.f}, {100.f, 25.f}, 0));

    GameState gs;
    gs.capture(p, b, bloki, 240, 2);
    assert(gs.getBlocks().size() == 2);

    // drugie wywolanie capture nie moze podwoic blokow
    gs.capture(p, b, bloki, 240, 2);
    assert(gs.getBlocks().size() == 2);

    assert(gs.saveToFile(tmpFile));

    GameState loaded;
    assert(!loaded.loadFromFile("plik_ktory_nie_istnieje_12345.txt"));
    assert(loaded.loadFromFile(tmpFile));
    assert(prawieRowne(loaded.getPaddlePosition().x, 250.f));
    assert(prawieRowne(loaded.getBallPosition().x, 180.f));
    assert(prawieRowne(loaded.getBallVelocity().x, -3.5f));
    assert(prawieRowne(loaded.getBallVelocity().y, 4.5f));
    assert(loaded.getBlocks().size() == 2);
    assert(loaded.getBlocks()[0].hp == 3);
    assert(loaded.getBlocks()[1].hp == 0);
    assert(loaded.hasSavedScore() && loaded.getScore() == 240);
    assert(loaded.hasSavedLives() && loaded.getLives() == 2);

    // stary plik bez SCORE i LIVES dalej ma dzialac
    std::ofstream legacy(tmpLegacy);
    legacy << "PADDLE 200 440\nBALL 150 250 3 -4\nBLOCKS_COUNT 1\n0 50 2\n";
    legacy.close();

    GameState loadedLegacy;
    assert(loadedLegacy.loadFromFile(tmpLegacy));
    assert(!loadedLegacy.hasSavedScore());
    assert(!loadedLegacy.hasSavedLives());

    Paletka p2(0.f, 0.f, 100.f, 20.f, 8.f);
    Pilka b2(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> bloki2;
    loaded.apply(p2, b2, bloki2, {100.f, 25.f});

    assert(prawieRowne(p2.getX(), 250.f) && prawieRowne(p2.getY(), 440.f));
    assert(prawieRowne(b2.getX(), 180.f) && prawieRowne(b2.getVx(), -3.5f));
    assert(bloki2.size() == 2);
    assert(bloki2[0].getHP() == 3 && !bloki2[0].isDestroyed());
    assert(bloki2[1].getHP() == 0 && bloki2[1].isDestroyed());

    std::remove(tmpFile.c_str());
    std::remove(tmpLegacy.c_str());
    std::cout << "[OK] GameState\n";
}

int main() {
    testPaletka();
    testPilka();
    testOdbicieOptyczne();
    testStone();
    testGameState();
    std::cout << "Wszystkie testy zakonczone pomyslnie!\n";
    return 0;
}
