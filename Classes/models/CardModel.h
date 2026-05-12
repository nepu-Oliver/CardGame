#ifndef CARDGAME_CARDMODEL_H
#define CARDGAME_CARDMODEL_H

#include <string>

class CardModel {
public:
    CardModel() noexcept;
    CardModel(int cardId, int suit, int rank, bool faceUp = false, float posX = 0.0f, float posY = 0.0f) noexcept;

    int getCardId() const noexcept;
    int getSuit() const noexcept;
    int getRank() const noexcept;
    float getPosX() const noexcept;
    float getPosY() const noexcept;
    bool isFaceUp() const noexcept;
    bool isRemoved() const noexcept;

    void setFaceUp(bool faceUp) noexcept;
    void setRemoved(bool removed) noexcept;
    void setPosition(float posX, float posY) noexcept;

    std::string serialize() const;
    static CardModel deserialize(const std::string& text);

private:
    int _cardId;
    int _suit;
    int _rank;
    float _posX;
    float _posY;
    bool _faceUp;
    bool _removed;
};

#endif // CARDGAME_CARDMODEL_H
