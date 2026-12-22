#include "GameState.h"
#include <fstream>

void GameState::capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki,
                        int currentScore, int currentLives) {
    paddlePosition = paletka.getPosition();
    ballPosition = pilka.getPosition();
    ballVelocity = pilka.getVelocity();

    // najpierw czyscimy zeby sie bloki nie dublowaly przy kolejnym zapisie
    blocks.clear();
    for (int i = 0; i < (int)bloki.size(); i++) {
        sf::Vector2f pos = bloki[i].getPosition();
        BlockData dane;
        dane.x = pos.x;
        dane.y = pos.y;
        dane.hp = bloki[i].getHP();
        blocks.push_back(dane);
    }

    if (currentScore >= 0) {
        score = currentScore;
        hasScore = true;
    } else {
        score = 0;
        hasScore = false;
    }

    if (currentLives >= 0) {
        lives = currentLives;
        hasLives = true;
    } else {
        lives = 3;
        hasLives = false;
    }
}

bool GameState::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
         << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (int i = 0; i < (int)blocks.size(); i++) {
        file << blocks[i].x << " " << blocks[i].y << " " << blocks[i].hp << "\n";
    }

    // dopisujemy punkty i zycia na koncu zeby stary format dalej sie wczytywal
    if (hasScore) {
        file << "SCORE " << score << "\n";
    }
    if (hasLives) {
        file << "LIVES " << lives << "\n";
    }

    file.close();
    if (file.fail()) {
        return false;
    }
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    // wczytujemy najpierw do zmiennych pomocniczych w razie gdyby plik byl popsuty
    std::string label;
    sf::Vector2f tmpPaddle;
    sf::Vector2f tmpBallPos;
    sf::Vector2f tmpBallVel;
    int blockCount = 0;

    if (!(file >> label >> tmpPaddle.x >> tmpPaddle.y) || label != "PADDLE") {
        return false;
    }
    if (!(file >> label >> tmpBallPos.x >> tmpBallPos.y >> tmpBallVel.x >> tmpBallVel.y) || label != "BALL") {
        return false;
    }
    if (!(file >> label >> blockCount) || label != "BLOCKS_COUNT" || blockCount < 0 || blockCount > 10000) {
        return false;
    }

    std::vector<BlockData> tmpBlocks;
    for (int i = 0; i < blockCount; i++) {
        BlockData data;
        if (!(file >> data.x >> data.y >> data.hp)) {
            return false;
        }
        tmpBlocks.push_back(data);
    }

    int tmpScore = 0;
    int tmpLives = 3;
    bool tmpHasScore = false;
    bool tmpHasLives = false;

    // jak na koncu sa dodatkowe linie SCORE / LIVES to je tez bierzemy
    while (file >> label) {
        if (label == "SCORE") {
            if (!(file >> tmpScore) || tmpScore < 0) {
                return false;
            }
            tmpHasScore = true;
        } else if (label == "LIVES") {
            if (!(file >> tmpLives) || tmpLives < 0) {
                return false;
            }
            tmpHasLives = true;
        } else {
            return false;
        }
    }

    paddlePosition = tmpPaddle;
    ballPosition = tmpBallPos;
    ballVelocity = tmpBallVel;
    blocks = tmpBlocks; // po prostu kopiujemy wektor
    score = tmpScore;
    lives = tmpLives;
    hasScore = tmpHasScore;
    hasLives = tmpHasLives;
    return true;
}

void GameState::apply(Paletka& paletka, Pilka& pilka, std::vector<Stone>& bloki, sf::Vector2f blockSize) const {
    paletka.setPosition(paddlePosition);
    pilka.reset(ballPosition, ballVelocity);

    bloki.clear();
    for (int i = 0; i < (int)blocks.size(); i++) {
        bloki.push_back(Stone({blocks[i].x, blocks[i].y}, blockSize, blocks[i].hp));
    }
}
