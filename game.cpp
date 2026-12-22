#include "game.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <optional>

sf::String Game::toSfString(const std::string& utf8) {
    return sf::String::fromUtf8(utf8.begin(), utf8.end());
}

// proste wyswietlanie sekund w calosci (zaokraglone w gore)
std::string Game::formatujCzas(float sekundy) {
    if (sekundy < 0.f) {
        sekundy = 0.f;
    }
    int cale = (int)std::ceil(sekundy);
    return std::to_string(cale) + "s";
}

float Game::losujPrzerweStrefy() {
    int zakres = (int)(STREFA_MAX_PRZERWA - STREFA_MIN_PRZERWA);
    int los = std::rand() % (zakres + 1); // od 0 do 6 -> czyli 10..16 sekund
    return STREFA_MIN_PRZERWA + (float)los;
}

Game::Game()
    : m_paletka(WIDTH / 2.f, PADDLE_START_Y, PADDLE_BASE_WIDTH, 20.f, 8.f),
      m_pilka(WIDTH / 2.f, BALL_START_Y, 0.f, PREDKOSC_PILKI, 8.f) {
    // ustawiamy ziarno losowania raz na starcie programu
    std::srand((unsigned int)std::time(nullptr));

    m_window.create(sf::VideoMode({(unsigned int)WIDTH, (unsigned int)HEIGHT}), "Arkanoid+");
    m_window.setFramerateLimit(60);

    // w SFML 3 jest openFromFile; jak nie ma w folderze to bierzemy z Windowsa
    m_fontLoaded = m_font.openFromFile("arial.ttf");
    if (!m_fontLoaded) {
        m_fontLoaded = m_font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }
    if (!m_fontLoaded) {
        std::cerr << "Uwaga: nie udalo sie zaladowac czcionki arial.ttf!\n";
    }

    // menu tworzymy dopiero tutaj zeby mialo juz zaladowana czcionke
    m_menu = new Menu(m_font, WIDTH, HEIGHT);

    zbudujPlansze();
    loadScores();
    resetujEfektyRozgrywki();
    przygotujSerw(false);
}

Game::~Game() {
    delete m_menu;
}

void Game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        update(dt);
        render();
    }
}

void Game::zbudujPlansze() {
    m_bloki.clear();

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = (float)x * (ROZMIAR_BLOKU_X + ODSTEP_BLOKU);
            float posY = (float)y * (ROZMIAR_BLOKU_Y + ODSTEP_BLOKU) + 50.f;
            int L = 1;
            if (y < 1) {
                L = 3;
            } else if (y < 3) {
                L = 2;
            }
            m_bloki.push_back(Stone({posX, posY}, blockSize(), L));
        }
    }
}

void Game::resetujEfektyRozgrywki() {
    m_strefa = TypStrefy::Brak;
    m_strefaTimer = 0.f;
    m_weakHitCounter = 0;
    m_doNastepnejStrefy = losujPrzerweStrefy();

    m_nagrodaPilki = NagrodaPilki::Brak;
    aktualizujWygladPilki();

    m_widePaddleTimer = 0.f;
    m_paletka.setSzerokosc(PADDLE_BASE_WIDTH);
    m_paletka.setWyrozniona(false);
    m_paletka.clampToBounds(WIDTH);

    m_arrowBeamTimer = 0.f;
    m_bombWaveTimer = 0.f;
}

void Game::aktualizujWygladPilki() {
    if (m_nagrodaPilki == NagrodaPilki::Strzala) {
        m_pilka.setWyglad(sf::Color(0, 235, 255), sf::Color::White, 2.5f);
    } else if (m_nagrodaPilki == NagrodaPilki::Bomba) {
        m_pilka.setWyglad(sf::Color(255, 110, 20), sf::Color::Yellow, 2.5f);
    } else {
        m_pilka.setWyglad(sf::Color::White, sf::Color::Transparent, 0.f);
    }
}

void Game::przygotujSerw(bool latwyStart) {
    m_paletka.setPosition({WIDTH / 2.f, PADDLE_START_Y});
    m_paletka.clampToBounds(WIDTH);

    // losujemy w lewo albo w prawo
    float strona = 1.f;
    if (std::rand() % 2 == 0) {
        strona = -1.f;
    }

    // po stracie zycia dajemy mniejszy kat zeby pilka zawsze trafila w paletke na srodku
    float losowyKat = 0.f;
    if (latwyStart) {
        losowyKat = (float)(6 + std::rand() % 9); // 6..14 stopni
    } else {
        losowyKat = (float)(15 + std::rand() % 26); // 15..40 stopni
    }

    float katDeg = strona * losowyKat;
    float katRad = katDeg * (PI / 180.f);

    std::cout << "Serw (" << (latwyStart ? "latwy" : "startowy")
              << "): kat = " << katDeg << " st.\n";

    float vx = PREDKOSC_PILKI * std::sin(katRad);
    float vy = PREDKOSC_PILKI * std::cos(katRad);

    m_pilka.reset({WIDTH / 2.f, BALL_START_Y}, {vx, vy});
    m_serveTimer = CZAS_PRZED_SERWEM;
}

void Game::nowaGra() {
    m_score = 0;
    m_lives = POCZATKOWE_ZYCIA;
    zbudujPlansze();
    resetujEfektyRozgrywki();
    przygotujSerw(false);
    m_statusMessage = "";
    m_statusTimer = 0.f;
}

void Game::losujNowaStrefe() {
    if (std::rand() % 2 == 0) {
        m_strefaLewa = true;
    } else {
        m_strefaLewa = false;
    }

    int typ = std::rand() % 4;
    if (typ == 0) {
        m_strefa = TypStrefy::Obrazenia2x;
        setStatus("STREFA: Obrażenia x2!", 2.f);
    } else if (typ == 1) {
        m_strefa = TypStrefy::ObrazeniaPolowa;
        setStatus("STREFA: Obrażenia x0.5 (co 2. hit)!", 2.f);
    } else if (typ == 2) {
        m_strefa = TypStrefy::Spowolnienie;
        setStatus("STREFA: Spowolnienie piłki (-20%)!", 2.f);
    } else {
        m_strefa = TypStrefy::Przyspieszenie;
        setStatus("STREFA: Przyspieszenie piłki (+20%)!", 2.f);
    }

    m_weakHitCounter = 0;
    m_strefaTimer = STREFA_CZAS_TRWANIA;
}

void Game::aktualizujStrefe(float dt) {
    if (m_strefa != TypStrefy::Brak) {
        m_strefaTimer -= dt;
        if (m_strefaTimer <= 0.f) {
            m_strefa = TypStrefy::Brak;
            m_strefaTimer = 0.f;
            m_weakHitCounter = 0;
            m_doNastepnejStrefy = losujPrzerweStrefy();
        }
    } else {
        m_doNastepnejStrefy -= dt;
        if (m_doNastepnejStrefy <= 0.f) {
            losujNowaStrefe();
        }
    }
}

bool Game::czyWStrefie(float x) const {
    if (m_strefa == TypStrefy::Brak) {
        return false;
    }
    bool lewa = (x < WIDTH / 2.f);
    return lewa == m_strefaLewa;
}

bool Game::czyStrefaPodwajaObrazenia(float x) const {
    return (m_strefa == TypStrefy::Obrazenia2x) && czyWStrefie(x);
}

int Game::obliczObrazeniaNormalne(float hitX) {
    if (czyWStrefie(hitX)) {
        if (m_strefa == TypStrefy::Obrazenia2x) {
            return 2;
        }
        if (m_strefa == TypStrefy::ObrazeniaPolowa) {
            // najprosciej z licznikiem - parzyste trafienie bije, nieparzyste nie
            m_weakHitCounter++;
            if (m_weakHitCounter % 2 == 1) {
                setStatus("Osłabione trafienie (0 obr. - 1/2)", 1.0f);
                return 0;
            }
            m_weakHitCounter = 0;
            setStatus("Osłabione trafienie (1 obr. - 2/2)", 1.0f);
            return 1;
        }
    }
    return 1;
}

bool Game::zadajObrazeniaBlokowi(Stone& blok, int obrazenia) {
    if (blok.isDestroyed() || obrazenia <= 0) {
        return false;
    }
    int hpPrzed = blok.getHP();
    blok.trafienie(obrazenia);
    int zadane = hpPrzed - blok.getHP();
    if (zadane > 0) {
        m_score += zadane * 10;
        if (blok.isDestroyed()) {
            m_score += 10;
        }
    }
    return blok.isDestroyed();
}

void Game::aktywujStrzale(sf::Vector2f hitPos, sf::Vector2f hitCenter) {
    m_nagrodaPilki = NagrodaPilki::Brak;
    aktualizujWygladPilki();

    int trafione = 0;
    for (int i = 0; i < (int)m_bloki.size(); i++) {
        if (m_bloki[i].isDestroyed()) continue;
        sf::Vector2f cPos = m_bloki[i].getPosition();
        // ta sama kolumna i wszystko nad trafionym blokiem (y rosnie w dol)
        if (std::abs(cPos.x - hitPos.x) < ROZMIAR_BLOKU_X * 0.5f && cPos.y <= hitPos.y + 1.f) {
            int dmg = 1;
            if (czyStrefaPodwajaObrazenia(blockCenter(m_bloki[i]).x)) {
                dmg = 2;
            }
            zadajObrazeniaBlokowi(m_bloki[i], dmg);
            trafione++;
        }
    }

    m_arrowBeamX = hitCenter.x;
    m_arrowBeamBottomY = hitCenter.y + ROZMIAR_BLOKU_Y / 2.f;
    m_arrowBeamTimer = 0.35f;
    setStatus("Strzała! Trafiono " + std::to_string(trafione) + " bl.", 1.6f);
}

void Game::aktywujBombe(sf::Vector2f hitPos, sf::Vector2f hitCenter) {
    m_nagrodaPilki = NagrodaPilki::Brak;
    aktualizujWygladPilki();

    float stepX = ROZMIAR_BLOKU_X + ODSTEP_BLOKU;
    float stepY = ROZMIAR_BLOKU_Y + ODSTEP_BLOKU;

    int trafione = 0;
    for (int i = 0; i < (int)m_bloki.size(); i++) {
        if (m_bloki[i].isDestroyed()) continue;
        sf::Vector2f cPos = m_bloki[i].getPosition();
        // kwadrat 3x3 wokol trafionego bloku (specjalnie nie odpalamy kolejnych nagrod)
        if (std::abs(cPos.x - hitPos.x) <= stepX * 1.15f &&
            std::abs(cPos.y - hitPos.y) <= stepY * 1.15f) {
            int dmg = 1;
            if (czyStrefaPodwajaObrazenia(blockCenter(m_bloki[i]).x)) {
                dmg = 2;
            }
            zadajObrazeniaBlokowi(m_bloki[i], dmg);
            trafione++;
        }
    }

    m_bombWavePos = hitCenter;
    m_bombWaveTimer = 0.35f;
    setStatus("Bomba 3x3! Trafiono " + std::to_string(trafione) + " bl.", 1.6f);
}

void Game::losujNagrode() {
    int los = std::rand() % 100; // liczba od 0 do 99

    if (los < SZANSA_PALETKA_PROC) {
        m_widePaddleTimer = CZAS_SZERSZEJ_PALETKI;
        m_paletka.setSzerokosc(PADDLE_BASE_WIDTH * 2.f);
        m_paletka.setWyrozniona(true);
        m_paletka.clampToBounds(WIDTH);
        setStatus("NAGRODA: Paletka 2x (10 s)!", 2.5f);
    } else if (m_nagrodaPilki == NagrodaPilki::Brak) {
        // nie nadpisujemy jak juz mamy strzale albo bombe na pilce
        if (los < SZANSA_PALETKA_PROC + SZANSA_STRZALA_PROC) {
            m_nagrodaPilki = NagrodaPilki::Strzala;
            aktualizujWygladPilki();
            setStatus("NAGRODA: Strzała penetrująca!", 2.5f);
        } else if (los < SZANSA_PALETKA_PROC + SZANSA_STRZALA_PROC + SZANSA_BOMBA_PROC) {
            m_nagrodaPilki = NagrodaPilki::Bomba;
            aktualizujWygladPilki();
            setStatus("NAGRODA: Bomba 3x3!", 2.5f);
        }
    }
}

// proste sortowanie malejace (tu i tak jest max 5-6 wynikow wiec bez roznicy)
void Game::posortujWyniki() {
    for (int i = 0; i < (int)m_topScores.size(); i++) {
        for (int j = i + 1; j < (int)m_topScores.size(); j++) {
            if (m_topScores[j] > m_topScores[i]) {
                int tmp = m_topScores[i];
                m_topScores[i] = m_topScores[j];
                m_topScores[j] = tmp;
            }
        }
    }
}

void Game::loadScores() {
    m_topScores.clear();
    std::ifstream file(SCORES_FILE);
    if (!file.is_open()) {
        return;
    }

    int score = 0;
    while (file >> score) {
        m_topScores.push_back(score);
    }
    posortujWyniki();
    if (m_topScores.size() > 5) {
        m_topScores.resize(5);
    }
}

void Game::saveScore(int score) {
    if (score <= 0) {
        return;
    }
    loadScores();
    m_topScores.push_back(score);
    posortujWyniki();
    if (m_topScores.size() > 5) {
        m_topScores.resize(5);
    }

    std::ofstream file(SCORES_FILE);
    if (!file.is_open()) {
        return;
    }
    for (int i = 0; i < (int)m_topScores.size(); i++) {
        file << m_topScores[i] << "\n";
    }
}

void Game::setStatus(const std::string& msg, float duration) {
    m_statusMessage = msg;
    m_statusTimer = duration;
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            handleKeyPressed(keyPressed->code);
        }
    }
}

void Game::handleKeyPressed(sf::Keyboard::Key code) {
    switch (m_stan) {
        case StanGry::Menu:
            if (code == sf::Keyboard::Key::Up || code == sf::Keyboard::Key::W) {
                m_menu->przesunG();
            } else if (code == sf::Keyboard::Key::Down || code == sf::Keyboard::Key::S) {
                m_menu->przesunD();
            } else if (code == sf::Keyboard::Key::Enter) {
                int wybor = m_menu->getSelectedItem();
                if (wybor == 0) {
                    nowaGra();
                    m_stan = StanGry::Playing;
                } else if (wybor == 1) {
                    if (m_gameState.loadFromFile(SAVE_FILE)) {
                        resetujEfektyRozgrywki();
                        m_gameState.apply(m_paletka, m_pilka, m_bloki, blockSize());
                        m_paletka.clampToBounds(WIDTH);
                        m_pilka.setSpeed(PREDKOSC_PILKI);
                        if (m_gameState.hasSavedScore()) {
                            m_score = m_gameState.getScore();
                        } else {
                            m_score = 0;
                        }
                        if (m_gameState.hasSavedLives() && m_gameState.getLives() > 0) {
                            m_lives = m_gameState.getLives();
                        } else {
                            m_lives = POCZATKOWE_ZYCIA;
                        }
                        m_serveTimer = 0.f;
                        m_stan = StanGry::Playing;
                        setStatus("Gra wczytana!");
                        std::cout << "Gra wczytana z pliku " << SAVE_FILE << "!\n";
                    } else {
                        setStatus("Brak lub bledny plik zapis.txt!");
                        std::cerr << "Blad: nie udalo sie wczytac pliku " << SAVE_FILE << "\n";
                    }
                } else if (wybor == 2) {
                    loadScores();
                    m_stan = StanGry::Scores;
                } else if (wybor == 3) {
                    m_window.close();
                }
            } else if (code == sf::Keyboard::Key::Escape) {
                m_window.close();
            }
            break;

        case StanGry::Playing:
            if (code == sf::Keyboard::Key::P) {
                m_gameState.capture(m_paletka, m_pilka, m_bloki, m_score, m_lives);
                m_stan = StanGry::Paused;
                std::cout << "Pauza - zapisano stan w pamieci.\n";
            } else if (code == sf::Keyboard::Key::F5) {
                m_gameState.capture(m_paletka, m_pilka, m_bloki, m_score, m_lives);
                if (m_gameState.saveToFile(SAVE_FILE)) {
                    setStatus("Gra zapisana!");
                    std::cout << "Gra zapisana!\n";
                } else {
                    setStatus("Blad zapisu pliku!");
                    std::cerr << "Blad: nie udalo sie zapisac pliku " << SAVE_FILE << "\n";
                }
            } else if (code == sf::Keyboard::Key::Escape) {
                m_stan = StanGry::Menu;
            }
            break;

        case StanGry::Paused:
            if (code == sf::Keyboard::Key::P) {
                m_stan = StanGry::Playing;
            } else if (code == sf::Keyboard::Key::F5) {
                if (m_gameState.saveToFile(SAVE_FILE)) {
                    setStatus("Gra zapisana!");
                    std::cout << "Gra zapisana!\n";
                } else {
                    setStatus("Blad zapisu pliku!");
                    std::cerr << "Blad: nie udalo sie zapisac pliku " << SAVE_FILE << "\n";
                }
            } else if (code == sf::Keyboard::Key::Escape) {
                m_stan = StanGry::Menu;
            }
            break;

        case StanGry::Scores:
            if (code == sf::Keyboard::Key::Escape || code == sf::Keyboard::Key::Enter) {
                m_stan = StanGry::Menu;
            }
            break;

        case StanGry::GameOver:
        case StanGry::Victory:
            if (code == sf::Keyboard::Key::Enter) {
                nowaGra();
                m_stan = StanGry::Playing;
            } else if (code == sf::Keyboard::Key::Escape) {
                m_stan = StanGry::Menu;
            }
            break;
    }
}

void Game::update(sf::Time dt) {
    float clampedDt = dt.asSeconds();
    if (clampedDt > 0.1f) {
        clampedDt = 0.1f; // zeby po zawieszce okna nie uciekl caly timer
    }

    if (m_statusTimer > 0.f) {
        m_statusTimer -= clampedDt;
        if (m_statusTimer <= 0.f) {
            m_statusMessage = "";
        }
    }

    if (m_arrowBeamTimer > 0.f) {
        m_arrowBeamTimer -= clampedDt;
        if (m_arrowBeamTimer < 0.f) m_arrowBeamTimer = 0.f;
    }
    if (m_bombWaveTimer > 0.f) {
        m_bombWaveTimer -= clampedDt;
        if (m_bombWaveTimer < 0.f) m_bombWaveTimer = 0.f;
    }

    if (m_stan != StanGry::Playing) {
        return;
    }

    // paletka dziala od razu nawet w trakcie odliczania 1s
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    if (m_serveTimer > 0.f) {
        m_serveTimer -= clampedDt;
        if (m_serveTimer > 0.f) {
            return;
        }
        m_serveTimer = 0.f;
    }

    // odliczanie szerszej paletki
    if (m_widePaddleTimer > 0.f) {
        m_widePaddleTimer -= clampedDt;
        if (m_widePaddleTimer <= 0.f) {
            m_widePaddleTimer = 0.f;
            m_paletka.setSzerokosc(PADDLE_BASE_WIDTH);
            m_paletka.setWyrozniona(false);
            m_paletka.clampToBounds(WIDTH);
        }
    }

    aktualizujStrefe(clampedDt);

    // predkosc pilki w zaleznosci od strefy (+-20%)
    float mnoznikPredkosci = 1.f;
    if (czyWStrefie(m_pilka.getX())) {
        if (m_strefa == TypStrefy::Spowolnienie) {
            mnoznikPredkosci = 0.8f;
        } else if (m_strefa == TypStrefy::Przyspieszenie) {
            mnoznikPredkosci = 1.2f;
        }
    }
    m_pilka.setSpeed(PREDKOSC_PILKI * mnoznikPredkosci);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    m_pilka.collidePaddle(m_paletka);

    sf::FloatRect ballBounds = m_pilka.getGlobalBounds();
    for (int i = 0; i < (int)m_bloki.size(); i++) {
        if (m_bloki[i].isDestroyed()) continue;

        sf::FloatRect blockBounds = m_bloki[i].getGlobalBounds();
        std::optional<sf::FloatRect> overlap = ballBounds.findIntersection(blockBounds);
        if (overlap.has_value()) {
            sf::Vector2f hitPos = m_bloki[i].getPosition();
            sf::Vector2f hitCenter = blockCenter(m_bloki[i]);

            // odbijamy po osi gdzie pilka mniej weszla w blok
            if (overlap->size.x < overlap->size.y) {
                float dx = overlap->size.x;
                if (ballBounds.position.x < blockBounds.position.x) {
                    dx = -overlap->size.x;
                }
                m_pilka.reset({m_pilka.getX() + dx, m_pilka.getY()}, m_pilka.getVelocity());
                m_pilka.bounceX();
            } else {
                float dy = overlap->size.y;
                if (ballBounds.position.y < blockBounds.position.y) {
                    dy = -overlap->size.y;
                }
                m_pilka.reset({m_pilka.getX(), m_pilka.getY() + dy}, m_pilka.getVelocity());
                m_pilka.bounceY();
            }

            if (m_nagrodaPilki == NagrodaPilki::Strzala) {
                aktywujStrzale(hitPos, hitCenter);
            } else if (m_nagrodaPilki == NagrodaPilki::Bomba) {
                aktywujBombe(hitPos, hitCenter);
            } else {
                int dmg = obliczObrazeniaNormalne(hitCenter.x);
                bool zniszczony = zadajObrazeniaBlokowi(m_bloki[i], dmg);
                if (zniszczony) {
                    losujNagrode();
                }
            }
            break;
        }
    }

    if (m_pilka.isBelowBottom(HEIGHT)) {
        m_lives--;
        if (m_lives <= 0) {
            saveScore(m_score);
            m_stan = StanGry::GameOver;
        } else {
            przygotujSerw(true);
        }
        return;
    }

    // sprawdzam czy zostal jeszcze jakis blok
    bool wszystkieZniszczone = true;
    for (int i = 0; i < (int)m_bloki.size(); i++) {
        if (!m_bloki[i].isDestroyed()) {
            wszystkieZniszczone = false;
            break;
        }
    }
    if (wszystkieZniszczone) {
        saveScore(m_score);
        m_stan = StanGry::Victory;
    }
}

void Game::drawZoneOverlay() {
    if (m_strefa == TypStrefy::Brak) {
        return;
    }

    bool jestWzmocnieniem = (m_strefa == TypStrefy::Obrazenia2x || m_strefa == TypStrefy::Spowolnienie);

    sf::Color tint = sf::Color(235, 50, 50, 46);
    sf::Color accent = sf::Color(255, 95, 95, 185);
    if (jestWzmocnieniem) {
        tint = sf::Color(40, 220, 90, 42);
        accent = sf::Color(90, 255, 140, 175);
    }

    float startX = WIDTH / 2.f;
    if (m_strefaLewa) {
        startX = 0.f;
    }

    sf::RectangleShape rect({WIDTH / 2.f, HEIGHT});
    rect.setPosition({startX, 0.f});
    rect.setFillColor(tint);
    m_window.draw(rect);

    sf::RectangleShape divider({2.f, HEIGHT});
    divider.setPosition({WIDTH / 2.f - 1.f, 0.f});
    divider.setFillColor(accent);
    m_window.draw(divider);

    std::string opis = "";
    if (m_strefa == TypStrefy::Obrazenia2x) opis = "OBR. x2";
    else if (m_strefa == TypStrefy::ObrazeniaPolowa) opis = "OBR. x0.5";
    else if (m_strefa == TypStrefy::Spowolnienie) opis = "CZAS -20%";
    else if (m_strefa == TypStrefy::Przyspieszenie) opis = "CZAS +20%";
    opis += "  " + formatujCzas(m_strefaTimer);

    float labelX = WIDTH * 0.75f;
    if (m_strefaLewa) {
        labelX = WIDTH * 0.25f;
    }
    drawCenteredText(opis, 18u, accent, labelX, 325.f);
}

void Game::drawGameplay() {
    for (int i = 0; i < (int)m_bloki.size(); i++) {
        m_bloki[i].draw(m_window);
    }
    drawSpecialEffects();
    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
}

void Game::drawSpecialEffects() {
    if (m_arrowBeamTimer > 0.f) {
        float ratio = m_arrowBeamTimer / 0.35f;
        float width = 6.f + 14.f * ratio;
        float height = m_arrowBeamBottomY - 48.f;
        if (height < 0.f) height = 0.f;
        std::uint8_t alpha = (std::uint8_t)(210.f * ratio);

        sf::RectangleShape beam({width, height});
        beam.setOrigin({width / 2.f, 0.f});
        beam.setPosition({m_arrowBeamX, 48.f});
        beam.setFillColor(sf::Color(0, 235, 255, alpha));
        m_window.draw(beam);
    }

    if (m_bombWaveTimer > 0.f) {
        float ratio = m_bombWaveTimer / 0.35f;
        float radius = 18.f + (1.f - ratio) * 115.f;
        std::uint8_t alpha = (std::uint8_t)(235.f * ratio);
        std::uint8_t fillAlpha = (std::uint8_t)(75.f * ratio);

        sf::CircleShape ring(radius);
        ring.setOrigin({radius, radius});
        ring.setPosition(m_bombWavePos);
        ring.setFillColor(sf::Color(255, 130, 30, fillAlpha));
        ring.setOutlineThickness(4.f);
        ring.setOutlineColor(sf::Color(255, 215, 60, alpha));
        m_window.draw(ring);
    }
}

void Game::drawServePreview() {
    sf::Vector2f start = m_pilka.getPosition();
    sf::Vector2f vel = m_pilka.getVelocity();
    float len = std::sqrt(vel.x * vel.x + vel.y * vel.y);
    if (len < 0.0001f) return;

    sf::Vector2f dir = {vel.x / len, vel.y / len};
    sf::Vector2f koniec = {start.x + dir.x * 55.f, start.y + dir.y * 55.f};

    sf::Vertex linia[2];
    linia[0].position = start;
    linia[0].color = sf::Color(255, 255, 130, 220);
    linia[1].position = koniec;
    linia[1].color = sf::Color(255, 255, 130, 60);
    m_window.draw(linia, 2, sf::PrimitiveType::Lines);

    sf::CircleShape tip(3.5f);
    tip.setOrigin({3.5f, 3.5f});
    tip.setPosition(koniec);
    tip.setFillColor(sf::Color(255, 255, 130, 220));
    m_window.draw(tip);

    drawCenteredText("Gotowy...", 18u, sf::Color(255, 255, 160), WIDTH / 2.f, 365.f);
}

void Game::drawCenteredText(const std::string& utf8, unsigned int size, sf::Color color, float x, float y) {
    if (!m_fontLoaded) return;
    sf::Text text(m_font, toSfString(utf8), size);
    text.setFillColor(color);
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({x, y});
    m_window.draw(text);
}

void Game::drawHUD() {
    if (!m_fontLoaded) return;

    sf::Text scoreText(m_font, toSfString("Punkty: " + std::to_string(m_score)), 18u);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({12.f, 8.f});
    m_window.draw(scoreText);

    sf::Text livesText(m_font, toSfString("Życia: " + std::to_string(m_lives)), 18u);
    livesText.setFillColor(sf::Color::White);
    sf::FloatRect lb = livesText.getLocalBounds();
    livesText.setPosition({WIDTH - lb.size.x - 16.f, 8.f});
    m_window.draw(livesText);

    drawCenteredText("P - pauza   |   F5 - zapisz", 14u, sf::Color(180, 180, 180), WIDTH / 2.f, 18.f);

    std::string bonusy = "";
    if (m_nagrodaPilki == NagrodaPilki::Strzala) {
        bonusy += "[STRZAŁA GOTOWA]";
    } else if (m_nagrodaPilki == NagrodaPilki::Bomba) {
        bonusy += "[BOMBA 3x3 GOTOWA]";
    }
    if (m_widePaddleTimer > 0.f) {
        if (bonusy != "") bonusy += "   ";
        bonusy += "[PALETKA 2x: " + formatujCzas(m_widePaddleTimer) + "]";
    }
    if (bonusy != "") {
        sf::Color kolorBonusu = sf::Color(110, 240, 255);
        if (m_nagrodaPilki == NagrodaPilki::Bomba) {
            kolorBonusu = sf::Color(255, 175, 70);
        }
        drawCenteredText(bonusy, 13u, kolorBonusu, WIDTH / 2.f, 38.f);
    }
}

void Game::drawOverlay(const std::string& title, sf::Color titleColor, const std::vector<std::string>& lines) {
    sf::RectangleShape dim({WIDTH, HEIGHT});
    dim.setFillColor(sf::Color(0, 0, 0, 165));
    m_window.draw(dim);

    drawCenteredText(title, 38u, titleColor, WIDTH / 2.f, HEIGHT * 0.34f);
    for (int i = 0; i < (int)lines.size(); i++) {
        drawCenteredText(lines[i], 20u, sf::Color::White, WIDTH / 2.f, HEIGHT * 0.50f + (float)i * 34.f);
    }
}

void Game::drawScores() {
    drawCenteredText("NAJLEPSZE WYNIKI", 34u, sf::Color::Cyan, WIDTH / 2.f, 75.f);
    if (m_topScores.empty()) {
        drawCenteredText("Brak zapisanych wyników.", 22u, sf::Color(200, 200, 200), WIDTH / 2.f, 220.f);
    } else {
        for (int i = 0; i < (int)m_topScores.size(); i++) {
            std::string line = std::to_string(i + 1) + ".  " + std::to_string(m_topScores[i]) + " pkt";
            sf::Color kolor = sf::Color::White;
            if (i == 0) {
                kolor = sf::Color::Yellow;
            }
            drawCenteredText(line, 24u, kolor, WIDTH / 2.f, 160.f + (float)i * 40.f);
        }
    }
    drawCenteredText("Enter / Esc - powrót do menu", 16u, sf::Color(180, 180, 180), WIDTH / 2.f, HEIGHT * 0.88f);
}

void Game::render() {
    m_window.clear(sf::Color(18, 22, 32));

    switch (m_stan) {
        case StanGry::Menu:
            if (m_fontLoaded) {
                m_menu->draw(m_window);
            }
            break;

        case StanGry::Playing:
            drawZoneOverlay();
            drawGameplay();
            if (m_serveTimer > 0.f) {
                drawServePreview();
            }
            drawHUD();
            break;

        case StanGry::Paused:
            drawZoneOverlay();
            drawGameplay();
            drawHUD();
            drawOverlay("PAUZA", sf::Color::Yellow, {
                "P - wznów grę",
                "F5 - zapisz migawkę do zapis.txt",
                "Esc - powrót do menu"
            });
            break;

        case StanGry::Scores:
            drawScores();
            break;

        case StanGry::GameOver:
            drawGameplay();
            drawOverlay("KONIEC GRY", sf::Color::Red, {
                "Twój wynik: " + std::to_string(m_score) + " pkt",
                "Enter - nowa gra",
                "Esc - menu główne"
            });
            break;

        case StanGry::Victory:
            drawGameplay();
            drawOverlay("WYGRANA!", sf::Color::Green, {
                "Twój wynik: " + std::to_string(m_score) + " pkt",
                "Enter - zagraj ponownie",
                "Esc - menu główne"
            });
            break;
    }

    if (m_statusMessage != "") {
        drawCenteredText(m_statusMessage, 15u, sf::Color::Yellow, WIDTH / 2.f, HEIGHT - 16.f);
    }

    m_window.display();
}
