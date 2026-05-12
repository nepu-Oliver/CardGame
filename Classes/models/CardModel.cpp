#include "models/CardModel.h"

#include <sstream>
#include <vector>

CardModel::CardModel() noexcept
    : _cardId(0), _suit(0), _rank(0), _posX(0.0f), _posY(0.0f), _faceUp(false), _removed(false) {}

CardModel::CardModel(int cardId, int suit, int rank, bool faceUp, float posX, float posY) noexcept
    : _cardId(cardId), _suit(suit), _rank(rank), _posX(posX), _posY(posY), _faceUp(faceUp), _removed(false) {}

int CardModel::getCardId() const noexcept { return _cardId; }
int CardModel::getSuit() const noexcept { return _suit; }
int CardModel::getRank() const noexcept { return _rank; }
float CardModel::getPosX() const noexcept { return _posX; }
float CardModel::getPosY() const noexcept { return _posY; }
bool CardModel::isFaceUp() const noexcept { return _faceUp; }
bool CardModel::isRemoved() const noexcept { return _removed; }
void CardModel::setFaceUp(bool faceUp) noexcept { _faceUp = faceUp; }
void CardModel::setRemoved(bool removed) noexcept { _removed = removed; }
void CardModel::setPosition(float posX, float posY) noexcept { _posX = posX; _posY = posY; }

std::string CardModel::serialize() const {
    std::ostringstream oss;
    oss << _cardId << ',' << _suit << ',' << _rank << ',' << _posX << ',' << _posY << ',' << _faceUp << ',' << _removed;
    return oss.str();
}

CardModel CardModel::deserialize(const std::string& text) {
    std::istringstream iss(text);
    std::string token;
    std::vector<std::string> values;
    values.reserve(7);
    while (std::getline(iss, token, ',')) {
        values.push_back(token);
    }

    CardModel model(
        values.size() > 0 ? std::stoi(values[0]) : 0,
        values.size() > 1 ? std::stoi(values[1]) : 0,
        values.size() > 2 ? std::stoi(values[2]) : 0,
        values.size() > 5 ? std::stoi(values[5]) != 0 : false,
        values.size() > 3 ? std::stof(values[3]) : 0.0f,
        values.size() > 4 ? std::stof(values[4]) : 0.0f);
    model.setRemoved(values.size() > 6 && std::stoi(values[6]) != 0);
    return model;
}
