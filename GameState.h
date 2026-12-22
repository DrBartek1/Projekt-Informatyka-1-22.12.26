#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "paletka.h"
#include "Pilka.h"
#include "Stone.h"

// same gołe dane do zapisu w pliku txt
struct BlockData {
    float x;
    float y;
    int hp;
};

class GameState {
private:
    sf::Vector2f paddlePosition{0.f, 0.f};
    sf::Vector2f ballPosition{0.f, 0.f};
    sf::Vector2f ballVelocity{0.f, 0.f};
    std::vector<BlockData> blocks;
    int score = 0;
    int lives = 3;
    bool hasScore = false;
    bool hasLives = false;

public:
    // score i lives sa domyslnie -1 zeby starsze wywolania w testach dalej dzialaly
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki,
                 int currentScore = -1, int currentLives = -1);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki, sf::Vector2f blockSize) const;

    sf::Vector2f getPaddlePosition() const { return paddlePosition; }
    sf::Vector2f getBallPosition() const { return ballPosition; }
    sf::Vector2f getBallVelocity() const { return ballVelocity; }
    const std::vector<BlockData>& getBlocks() const { return blocks; }
    int getScore() const { return score; }
    int getLives() const { return lives; }
    bool hasSavedScore() const { return hasScore; }
    bool hasSavedLives() const { return hasLives; }
};
