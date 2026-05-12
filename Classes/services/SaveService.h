#ifndef CARDGAME_SAVESERVICE_H
#define CARDGAME_SAVESERVICE_H

#include <string>

class SaveService {
public:
    std::string normalizeSaveText(const std::string& text) const;
};

#endif // CARDGAME_SAVESERVICE_H
