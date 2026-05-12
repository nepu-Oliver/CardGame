#ifndef CARDGAME_GAMEVIEW_H
#define CARDGAME_GAMEVIEW_H

#include "cocos2d.h"
#include "models/GameStateModel.h"

#include <functional>
#include <unordered_map>
#include <vector>

class CardView;

class GameView : public cocos2d::Layer {
public:
    static GameView* create();
    void bindCardClick(const std::function<void(int)>& callback);
    void bindDrawClick(const std::function<void()>& callback);
    void bindUndoClick(const std::function<void()>& callback);
    void render(const GameStateModel& state);
    void showMessage(const std::string& message);
    bool animateCardMove(int cardId, const cocos2d::Vec2& position, float duration, const std::function<void()>& onComplete = nullptr);
    cocos2d::Vec2 resolveCardPosition(const GameStateModel& state, int cardId) const;

private:
    bool init() override;
    void buildLayout();
    void rebuildCards(const GameStateModel& state);
    CardView* createCardNode(const CardModel& model, const cocos2d::Vec2& position);
    CardView* findCardNode(int cardId) const;
    void syncCardNode(CardView* card, const CardModel& model, const cocos2d::Vec2& position, int zOrder);

private:
    cocos2d::LayerColor* _mainArea = nullptr;
    cocos2d::LayerColor* _bottomArea = nullptr;
    cocos2d::MenuItemLabel* _undoItem = nullptr;
    float _cardScale = 1.0f;
    float _cardWidth = 180.0f;
    float _cardHeight = 240.0f;
    std::function<void(int)> _onCardClick;
    std::function<void()> _onDrawClick;
    std::function<void()> _onUndoClick;
    std::unordered_map<int, CardView*> _cardNodes;
};

#endif // CARDGAME_GAMEVIEW_H
