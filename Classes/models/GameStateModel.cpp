#include "models/GameStateModel.h"

#include <sstream>

const std::vector<CardModel>& GameStateModel::getMainCards() const { return _mainCards; }
const std::vector<CardModel>& GameStateModel::getBottomCards() const { return _bottomCards; }
const std::vector<CardModel>& GameStateModel::getReserveCards() const { return _reserveCards; }
const std::vector<UndoRecordModel>& GameStateModel::getUndoRecords() const { return _undoRecords; }
std::vector<CardModel>& GameStateModel::mainCards() { return _mainCards; }
std::vector<CardModel>& GameStateModel::bottomCards() { return _bottomCards; }
std::vector<CardModel>& GameStateModel::reserveCards() { return _reserveCards; }
std::vector<UndoRecordModel>& GameStateModel::undoRecords() { return _undoRecords; }
int GameStateModel::getScore() const { return _score; }
void GameStateModel::setScore(int score) { _score = score; }
bool GameStateModel::isGameOver() const { return _gameOver; }
void GameStateModel::setGameOver(bool gameOver) { _gameOver = gameOver; }

std::string GameStateModel::serialize() const {
    std::ostringstream oss;
    oss << _score << '|' << _gameOver << '|';
    for (size_t i = 0; i < _mainCards.size(); ++i) {
        if (i > 0) oss << ';';
        oss << _mainCards[i].serialize();
    }
    oss << '|';
    for (size_t i = 0; i < _bottomCards.size(); ++i) {
        if (i > 0) oss << ';';
        oss << _bottomCards[i].serialize();
    }
    oss << '|';
    for (size_t i = 0; i < _reserveCards.size(); ++i) {
        if (i > 0) oss << ';';
        oss << _reserveCards[i].serialize();
    }
    return oss.str();
}

void GameStateModel::deserialize(const std::string& text) {
    std::istringstream iss(text);
    std::string scoreText, gameOverText, mainText, bottomText, reserveText;
    std::getline(iss, scoreText, '|');
    std::getline(iss, gameOverText, '|');
    std::getline(iss, mainText, '|');
    std::getline(iss, bottomText, '|');
    std::getline(iss, reserveText, '|');

    _score = scoreText.empty() ? 0 : std::stoi(scoreText);
    _gameOver = !gameOverText.empty() && std::stoi(gameOverText) != 0;
    _mainCards.clear();
    _bottomCards.clear();
    _reserveCards.clear();

    std::istringstream mainStream(mainText);
    std::string cardText;
    while (std::getline(mainStream, cardText, ';')) {
        if (!cardText.empty()) _mainCards.push_back(CardModel::deserialize(cardText));
    }

    std::istringstream bottomStream(bottomText);
    while (std::getline(bottomStream, cardText, ';')) {
        if (!cardText.empty()) _bottomCards.push_back(CardModel::deserialize(cardText));
    }

    std::istringstream reserveStream(reserveText);
    while (std::getline(reserveStream, cardText, ';')) {
        if (!cardText.empty()) _reserveCards.push_back(CardModel::deserialize(cardText));
    }
}
