#include "services/MatchService.h"

bool MatchService::canMatch(const CardModel& bottomCard, const CardModel& mainCard) const {
    if (bottomCard.isRemoved() || mainCard.isRemoved()) {
        return false;
    }
    const int diff = bottomCard.getRank() - mainCard.getRank();
    return diff == 1 || diff == -1;
}
