#ifndef CARDGAME_MATCHSERVICE_H
#define CARDGAME_MATCHSERVICE_H

#include "models/CardModel.h"

class MatchService {
public:
    bool canMatch(const CardModel& bottomCard, const CardModel& mainCard) const;
};

#endif // CARDGAME_MATCHSERVICE_H
