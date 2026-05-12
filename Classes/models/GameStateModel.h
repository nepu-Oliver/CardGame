#ifndef CARDGAME_GAMESTATEMODEL_H
#define CARDGAME_GAMESTATEMODEL_H

#include "models/CardModel.h"
#include "models/UndoRecordModel.h"

#include <string>
#include <vector>

class GameStateModel {
public:
    const std::vector<CardModel>& getMainCards() const;
    const std::vector<CardModel>& getBottomCards() const;
    const std::vector<CardModel>& getReserveCards() const;
    const std::vector<UndoRecordModel>& getUndoRecords() const;

    std::vector<CardModel>& mainCards();
    std::vector<CardModel>& bottomCards();
    std::vector<CardModel>& reserveCards();
    std::vector<UndoRecordModel>& undoRecords();

    int getScore() const;
    void setScore(int score);
    bool isGameOver() const;
    void setGameOver(bool gameOver);

    std::string serialize() const;
    void deserialize(const std::string& text);

private:
    std::vector<CardModel> _mainCards;
    std::vector<CardModel> _bottomCards;
    std::vector<CardModel> _reserveCards;
    std::vector<UndoRecordModel> _undoRecords;
    int _score = 0;
    bool _gameOver = false;
};

#endif // CARDGAME_GAMESTATEMODEL_H
