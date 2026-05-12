#ifndef CARDGAME_CARDVIEW_H
#define CARDGAME_CARDVIEW_H

#include "cocos2d.h"
#include "models/CardModel.h"

#include <functional>

class CardView : public cocos2d::Node {
public:
    static CardView* create(const CardModel& model, const cocos2d::Size& size);
    void setModel(const CardModel& model);
    void setSelected(bool selected);
    void setOnClicked(const std::function<void(int)>& onClicked);
    int getCardId() const;
    void setFaceUp(bool faceUp);
    void moveTo(const cocos2d::Vec2& position, float duration = 0.18f);

private:
    bool init(const CardModel& model, const cocos2d::Size& size);
    void refresh();
    bool containsTouchPoint(const cocos2d::Vec2& location) const;
    std::string getSuitName() const;
    std::string getRankName() const;
    bool isRedSuit() const;

private:
    CardModel _model;
    cocos2d::LayerColor* _background = nullptr;
    cocos2d::Label* _label = nullptr;
    cocos2d::Sprite* _cardSprite = nullptr;
    cocos2d::Sprite* _suitSprite = nullptr;
    cocos2d::Sprite* _numberSprite = nullptr;
    bool _selected = false;
    std::function<void(int)> _onClicked;
};

#endif // CARDGAME_CARDVIEW_H
