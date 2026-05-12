#ifndef CARDGAME_CARDMANAGER_H
#define CARDGAME_CARDMANAGER_H

#include "models/CardModel.h"

#include <string>
#include <vector>

struct LevelCardPlacement {
    CardModel card;
};

struct LevelData {
    std::vector<CardModel> playfield;
    std::vector<CardModel> stack;
};

class CardManager {
public:
    LevelData loadLevelData(const std::string& path) const;
};

#endif // CARDGAME_CARDMANAGER_H
