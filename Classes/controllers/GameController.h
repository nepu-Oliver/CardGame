#ifndef CARDGAME_GAMECONTROLLER_H
#define CARDGAME_GAMECONTROLLER_H

#include "cocos2d.h"
#include "models/GameStateModel.h"

#include <string>

class GameView;
class MatchService;
class CardManager;
class SaveService;

class GameController {
public:
    GameController();
    ~GameController();

    void attachView(GameView* view);
    void startNewGame();
    void onCardClicked(int cardId);
    void onDrawClicked();
    void onUndoClicked();
    const GameStateModel& getState() const;

private:
    void pushUndoRecord(const std::string& actionName);
    CardModel* findCardById(int cardId);
    CardModel* findMainCardById(int cardId);
    CardModel* findReserveCardById(int cardId);
    bool isPlayableMainCard(int cardId) const;
    bool isVisibleReserveCard(int cardId) const;
    void unlockCoveredCards();
    void animateMove(int cardId, const cocos2d::Vec2& to, float duration = 0.18f);
    void refreshView(const std::string& message);
    cocos2d::Vec2 resolveCardPosition(int cardId) const;

private:
    GameStateModel _state;
    GameView* _view = nullptr;
    MatchService* _matchService = nullptr;
    CardManager* _cardManager = nullptr;
    SaveService* _saveService = nullptr;
    int _selectedCardId = 0;
};

#endif // CARDGAME_GAMECONTROLLER_H
