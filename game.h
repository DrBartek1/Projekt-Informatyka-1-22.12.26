#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"
#include "Menu.h"

enum class StanGry {
    Menu,
    Playing,
    Paused,
    Scores,
    GameOver,
    Victory
};

enum class TypStrefy {
    Brak,
    Obrazenia2x,     // zielona: 2x obrazenia
    ObrazeniaPolowa, // czerwona: co drugie trafienie zabiera 1 HP
    Spowolnienie,    // zielona: 20% wolniej
    Przyspieszenie   // czerwona: 20% szybciej
};

enum class NagrodaPilki {
    Brak,
    Strzala, // bije w gore w kolumnie (1 raz)
    Bomba    // obszar 3x3 (1 raz)
};

class Game {
private:
    const float PI = 3.14159265f;
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ODSTEP_BLOKU = 2.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * ODSTEP_BLOKU) / ILOSC_KOLUMN;
    const float PADDLE_BASE_WIDTH = 100.f;
    const float PADDLE_START_Y = 440.f;
    const float BALL_START_Y = 260.f;
    const float PREDKOSC_PILKI = 5.f;
    const float CZAS_PRZED_SERWEM = 1.0f;
    const int POCZATKOWE_ZYCIA = 3;

    // ustawienia stref
    const float STREFA_MIN_PRZERWA = 10.f;
    const float STREFA_MAX_PRZERWA = 16.f;
    const float STREFA_CZAS_TRWANIA = 6.0f;

    // szanse na nagrody w procentach (jak chcesz czesciej bombe/strzale to tu zmien liczby)
    const int SZANSA_PALETKA_PROC = 10;
    const int SZANSA_STRZALA_PROC = 5;
    const int SZANSA_BOMBA_PROC = 5;
    const float CZAS_SZERSZEJ_PALETKI = 10.0f;

    const std::string SAVE_FILE = "zapis.txt";
    const std::string SCORES_FILE = "wyniki.txt";

    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    sf::Font m_font;
    bool m_fontLoaded = false;
    Menu* m_menu = nullptr; // pointer zeby stworzyc menu dopiero po zaladowaniu czcionki

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    GameState m_gameState;

    StanGry m_stan = StanGry::Menu;
    int m_score = 0;
    int m_lives = 3;
    std::vector<int> m_topScores;

    float m_serveTimer = 0.f;
    std::string m_statusMessage;
    float m_statusTimer = 0.f;

    // zmienne od strefy
    TypStrefy m_strefa = TypStrefy::Brak;
    bool m_strefaLewa = true;
    float m_strefaTimer = 0.f;
    float m_doNastepnejStrefy = 12.f;
    int m_weakHitCounter = 0;

    // zmienne od nagrod
    NagrodaPilki m_nagrodaPilki = NagrodaPilki::Brak;
    float m_widePaddleTimer = 0.f;

    // efekty wizualne po strzale i bombie
    float m_arrowBeamTimer = 0.f;
    float m_arrowBeamX = 0.f;
    float m_arrowBeamBottomY = 0.f;

    float m_bombWaveTimer = 0.f;
    sf::Vector2f m_bombWavePos{0.f, 0.f};

    sf::String toSfString(const std::string& utf8);
    std::string formatujCzas(float sekundy);
    float losujPrzerweStrefy();

    sf::Vector2f blockSize() const { return {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}; }
    sf::Vector2f blockCenter(const Stone& b) const {
        sf::Vector2f pos = b.getPosition();
        return {pos.x + ROZMIAR_BLOKU_X / 2.f, pos.y + ROZMIAR_BLOKU_Y / 2.f};
    }

    void nowaGra();
    void zbudujPlansze();
    void przygotujSerw(bool latwyStart);
    void resetujEfektyRozgrywki();
    void aktualizujWygladPilki();
    void aktualizujStrefe(float dt);
    void losujNowaStrefe();
    bool czyWStrefie(float x) const;
    bool czyStrefaPodwajaObrazenia(float x) const;
    int obliczObrazeniaNormalne(float hitX);
    bool zadajObrazeniaBlokowi(Stone& blok, int obrazenia);
    void aktywujStrzale(sf::Vector2f hitPos, sf::Vector2f hitCenter);
    void aktywujBombe(sf::Vector2f hitPos, sf::Vector2f hitCenter);
    void losujNagrode();

    void posortujWyniki();
    void loadScores();
    void saveScore(int score);
    void setStatus(const std::string& msg, float duration = 2.f);

    void processEvents();
    void handleKeyPressed(sf::Keyboard::Key code);
    void update(sf::Time dt);
    void render();

    void drawZoneOverlay();
    void drawGameplay();
    void drawSpecialEffects();
    void drawServePreview();
    void drawHUD();
    void drawOverlay(const std::string& title, sf::Color titleColor, const std::vector<std::string>& lines);
    void drawScores();
    void drawCenteredText(const std::string& utf8, unsigned int size, sf::Color color, float x, float y);

public:
    Game();
    ~Game();
    void run();
};
