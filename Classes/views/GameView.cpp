#include "views/GameView.h"

#include "configs/GameConfig.h"
#include "views/CardView.h"

USING_NS_CC;

namespace {
constexpr float kLayoutLift = 100.0f;
constexpr float kMainLift = 180.0f;
}

GameView* GameView::create() {
    auto view = new (std::nothrow) GameView();
    if (view && view->init()) {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool GameView::init() {
    if (!Layer::init()) return false;
    buildLayout();
    return true;
}

void GameView::bindCardClick(const std::function<void(int)>& callback) { _onCardClick = callback; }
void GameView::bindDrawClick(const std::function<void()>& callback) { _onDrawClick = callback; }
void GameView::bindUndoClick(const std::function<void()>& callback) { _onUndoClick = callback; }

void GameView::buildLayout() {
    const Size visibleSize = Director::getInstance()->getVisibleSize();
    const Vec2 origin = Director::getInstance()->getVisibleOrigin();
    const float mainHeight = GameConfig::kMainAreaHeight;
    const float bottomHeight = GameConfig::kDeckAreaHeight;
    const float scale = visibleSize.width / GameConfig::kDesignWidth;

    _cardScale = scale;
    _cardWidth = GameConfig::kCardWidth * scale;
    _cardHeight = GameConfig::kCardHeight * scale;

    _mainArea = LayerColor::create(Color4B(176, 126, 66, 255), static_cast<int>(visibleSize.width), static_cast<int>(mainHeight));
    _mainArea->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
    _mainArea->setPosition(origin.x, origin.y + bottomHeight);
    addChild(_mainArea);

    _bottomArea = LayerColor::create(Color4B(152, 35, 160, 255), static_cast<int>(visibleSize.width), static_cast<int>(bottomHeight));
    _bottomArea->setAnchorPoint(Vec2::ANCHOR_BOTTOM_LEFT);
    _bottomArea->setPosition(origin);
    addChild(_bottomArea);

    auto undoLabel = Label::createWithSystemFont("Undo", "Arial", 28);
    _undoItem = MenuItemLabel::create(undoLabel, [this](Ref*) { if (_onUndoClick) _onUndoClick(); });
    _undoItem->setPosition(origin.x + visibleSize.width * 0.82f, origin.y + bottomHeight * 0.5f);

    auto menu = Menu::create(_undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu);
}

void GameView::render(const GameStateModel& state) {
    rebuildCards(state);
}

void GameView::showMessage(const std::string& message) {
    static_cast<void>(message);
}

void GameView::rebuildCards(const GameStateModel& state) {
    const Size visibleSize = Director::getInstance()->getVisibleSize();
    const Vec2 origin = Director::getInstance()->getVisibleOrigin();
    const float bottomHeight = GameConfig::kDeckAreaHeight;
    const float trayCenterX = origin.x + visibleSize.width * 0.5f;
    const float trayCenterY = origin.y + bottomHeight * 0.5f + kLayoutLift;
    const float pairGap = _cardWidth * 0.36f;
    const float reserveFrontX = trayCenterX - (_cardWidth + pairGap) * 0.5f;
    const float bottomCenterX = trayCenterX + (_cardWidth + pairGap) * 0.5f;
    const float fallbackX = origin.x + visibleSize.width * 0.22f;
    const float fallbackY = origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift;

    const std::vector<Vec2> mainSlots = {
        Vec2(origin.x + visibleSize.width * 0.22f, fallbackY),
        Vec2(origin.x + visibleSize.width * 0.22f + _cardWidth * 0.20f, fallbackY - _cardHeight * 0.52f),
        Vec2(origin.x + visibleSize.width * 0.22f + _cardWidth * 0.40f, fallbackY - _cardHeight * 1.04f),
        Vec2(origin.x + visibleSize.width * 0.60f, fallbackY),
        Vec2(origin.x + visibleSize.width * 0.60f + _cardWidth * 0.20f, fallbackY - _cardHeight * 0.52f),
        Vec2(origin.x + visibleSize.width * 0.60f + _cardWidth * 0.40f, fallbackY - _cardHeight * 1.04f)
    };

    for (auto& pair : _cardNodes) {
        if (pair.second) pair.second->setVisible(false);
    }

    for (size_t i = 0; i < state.getMainCards().size(); ++i) {
        const auto& model = state.getMainCards()[i];
        const Vec2 pos = (model.getPosX() != 0.0f || model.getPosY() != 0.0f)
            ? Vec2(model.getPosX(), model.getPosY() + kLayoutLift + kMainLift)
            : (i < mainSlots.size() ? mainSlots[i] : Vec2(fallbackX + i * 36.0f, fallbackY));
        auto* card = _cardNodes.count(model.getCardId()) ? _cardNodes[model.getCardId()] : createCardNode(model, pos);
        syncCardNode(card, model, pos, static_cast<int>(i + 2));
        _cardNodes[model.getCardId()] = card;
    }

    if (!state.getBottomCards().empty()) {
        const CardModel& topBottomCard = state.getBottomCards().back();
        const Vec2 bottomTopPos(bottomCenterX, trayCenterY);
        auto* card = _cardNodes.count(topBottomCard.getCardId()) ? _cardNodes[topBottomCard.getCardId()] : createCardNode(topBottomCard, bottomTopPos);
        syncCardNode(card, topBottomCard, bottomTopPos, 100);
        _cardNodes[topBottomCard.getCardId()] = card;
    }

    const size_t reservePreviewCount = std::min<size_t>(2, state.getReserveCards().size());
    for (size_t i = 0; i < reservePreviewCount; ++i) {
        const size_t index = state.getReserveCards().size() - reservePreviewCount + i;
        const auto& model = state.getReserveCards()[index];
        const float stackOffset = static_cast<float>(reservePreviewCount - 1 - i) * (_cardWidth * 0.18f);
        const Vec2 pos = Vec2(reserveFrontX - stackOffset, trayCenterY);
        auto* card = _cardNodes.count(model.getCardId()) ? _cardNodes[model.getCardId()] : createCardNode(model, pos);
        syncCardNode(card, model, pos, static_cast<int>(i + 2));
        _cardNodes[model.getCardId()] = card;
    }
}

CardView* GameView::createCardNode(const CardModel& model, const Vec2& position) {
    auto* card = CardView::create(model, Size(_cardWidth, _cardHeight));
    card->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    card->setPosition(position);
    card->setOnClicked([this](int cardId) { if (_onCardClick) _onCardClick(cardId); });
    addChild(card);
    return card;
}

cocos2d::Vec2 GameView::resolveCardPosition(const GameStateModel& state, int cardId) const {
    const Size visibleSize = Director::getInstance()->getVisibleSize();
    const Vec2 origin = Director::getInstance()->getVisibleOrigin();
    const float bottomHeight = GameConfig::kDeckAreaHeight;
    const float trayCenterX = origin.x + visibleSize.width * 0.5f;
    const float trayCenterY = origin.y + bottomHeight * 0.5f + kLayoutLift;
    const float pairGap = _cardWidth * 0.36f;
    const float reserveFrontX = trayCenterX - (_cardWidth + pairGap) * 0.5f;
    const float bottomCenterX = trayCenterX + (_cardWidth + pairGap) * 0.5f;

    const std::vector<Vec2> mainSlots = {
        Vec2(origin.x + visibleSize.width * 0.22f, origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift),
        Vec2(origin.x + visibleSize.width * 0.22f + _cardWidth * 0.20f, origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift - _cardHeight * 0.52f),
        Vec2(origin.x + visibleSize.width * 0.22f + _cardWidth * 0.40f, origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift - _cardHeight * 1.04f),
        Vec2(origin.x + visibleSize.width * 0.60f, origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift),
        Vec2(origin.x + visibleSize.width * 0.60f + _cardWidth * 0.20f, origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift - _cardHeight * 0.52f),
        Vec2(origin.x + visibleSize.width * 0.60f + _cardWidth * 0.40f, origin.y + visibleSize.height - (_cardHeight * 1.10f) + kLayoutLift + kMainLift - _cardHeight * 1.04f)
    };

    if (!state.getBottomCards().empty() && state.getBottomCards().back().getCardId() == cardId) {
        return Vec2(bottomCenterX, trayCenterY);
    }

    const size_t reservePreviewCount = std::min<size_t>(2, state.getReserveCards().size());
    for (size_t i = 0; i < reservePreviewCount; ++i) {
        const size_t index = state.getReserveCards().size() - reservePreviewCount + i;
        if (state.getReserveCards()[index].getCardId() == cardId) {
            const float stackOffset = static_cast<float>(reservePreviewCount - 1 - i) * (_cardWidth * 0.18f);
            return Vec2(reserveFrontX - stackOffset, trayCenterY);
        }
    }

    for (size_t i = 0; i < state.getMainCards().size(); ++i) {
        if (state.getMainCards()[i].getCardId() == cardId) {
            const auto& model = state.getMainCards()[i];
            if (model.getPosX() != 0.0f || model.getPosY() != 0.0f) {
                return Vec2(model.getPosX(), model.getPosY() + kLayoutLift + kMainLift);
            }
            return i < mainSlots.size() ? mainSlots[i] : Vec2::ZERO;
        }
    }

    return Vec2::ZERO;
}

void GameView::syncCardNode(CardView* card, const CardModel& model, const Vec2& position, int zOrder) {
    card->setVisible(true);
    card->setModel(model);
    card->setFaceUp(model.isFaceUp());
    card->stopAllActions();
    card->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    card->setPosition(position);
    card->setLocalZOrder(zOrder);
}

CardView* GameView::findCardNode(int cardId) const {
    auto it = _cardNodes.find(cardId);
    return it == _cardNodes.end() ? nullptr : it->second;
}

bool GameView::animateCardMove(int cardId, const Vec2& position, float duration, const std::function<void()>& onComplete) {
    auto* card = findCardNode(cardId);
    if (!card) {
        return false;
    }
    card->stopAllActions();
    auto action = MoveTo::create(duration, position);
    if (onComplete) {
        card->runAction(Sequence::create(action, CallFunc::create(onComplete), nullptr));
    } else {
        card->runAction(action);
    }
    return true;
}
