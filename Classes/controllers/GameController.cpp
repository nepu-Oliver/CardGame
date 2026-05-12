#include "controllers/GameController.h"

#include "configs/GameConfig.h"
#include "managers/CardManager.h"
#include "services/MatchService.h"
#include "services/SaveService.h"
#include "views/GameView.h"

#include <algorithm>
#include <cmath>

USING_NS_CC;

GameController::GameController()
    : _matchService(new MatchService()), _cardManager(new CardManager()), _saveService(new SaveService()) {}

GameController::~GameController() {
    delete _matchService;
    delete _cardManager;
    delete _saveService;
}

void GameController::attachView(GameView* view) {
    _view = view;
    if (_view) {
        _view->bindCardClick([this](int cardId) { onCardClicked(cardId); });
        _view->bindDrawClick([this]() { onDrawClicked(); });
        _view->bindUndoClick([this]() { onUndoClicked(); });
    }
}

void GameController::startNewGame() {
    _state = GameStateModel();
    _selectedCardId = 0;

    auto level = _cardManager->loadLevelData("res/levels/level_1.json");
    for (size_t i = 0; i < level.playfield.size(); ++i) {
        auto card = level.playfield[i];
        card.setFaceUp(true);
        _state.mainCards().push_back(card);
    }

    if (!level.stack.empty()) {
        auto bottom = level.stack.back();
        bottom.setFaceUp(true);
        _state.bottomCards().push_back(bottom);
        for (size_t i = 0; i + 1 < level.stack.size(); ++i) {
            auto card = level.stack[i];
            card.setFaceUp(true);
            _state.reserveCards().push_back(card);
        }
    }

    refreshView("New game");
}

void GameController::onCardClicked(int cardId) {
    CardModel* reserveCard = findReserveCardById(cardId);
    if (reserveCard && isVisibleReserveCard(cardId)) {
        pushUndoRecord("draw_replace");
        CardModel movedCard = *reserveCard;
        movedCard.setFaceUp(true);
        _state.bottomCards().push_back(movedCard);
        _state.reserveCards().erase(std::remove_if(_state.reserveCards().begin(), _state.reserveCards().end(),
            [cardId](const CardModel& card) { return card.getCardId() == cardId; }), _state.reserveCards().end());
        if (_view) {
            _view->animateCardMove(cardId, resolveCardPosition(cardId), 0.18f, [this]() { refreshView("Reserve card moved"); });
        }
        return;
    }

    CardModel* clicked = findMainCardById(cardId);
    if (!clicked || clicked->isRemoved() || !clicked->isFaceUp() || !isPlayableMainCard(cardId)) {
        return;
    }
    if (_state.bottomCards().empty()) {
        return;
    }

    CardModel& bottomTop = _state.bottomCards().back();
    if (_selectedCardId == 0) {
        if (_matchService->canMatch(bottomTop, *clicked)) {
            pushUndoRecord("match");
            bottomTop.setRemoved(true);
            clicked->setRemoved(true);
            CardModel movedCard = *clicked;
            movedCard.setRemoved(false);
            movedCard.setFaceUp(true);
            _state.bottomCards().push_back(movedCard);
            unlockCoveredCards();
            _state.setScore(_state.getScore() + 10);
            if (_view) {
                _view->animateCardMove(cardId, resolveCardPosition(cardId), 0.18f, [this]() { refreshView("Matched"); });
            }
        } else {
            refreshView("No match");
        }
    }
}

void GameController::onDrawClicked() {
    if (_state.reserveCards().empty()) {
        refreshView("Reserve empty");
        return;
    }

    pushUndoRecord("draw");
    auto drawn = _state.reserveCards().back();
    _state.reserveCards().pop_back();
    drawn.setFaceUp(true);
    _state.bottomCards().push_back(drawn);
    if (_view) {
        _view->animateCardMove(drawn.getCardId(), resolveCardPosition(drawn.getCardId()), 0.18f, [this]() { refreshView("Drew"); });
    }
}

void GameController::onUndoClicked() {
    if (_state.getUndoRecords().empty()) {
        refreshView("Nothing to undo");
        return;
    }

    const UndoRecordModel record = _state.getUndoRecords().back();
    _state.undoRecords().pop_back();

    GameStateModel previousState;
    previousState.deserialize(record.getPayload());

    const std::string actionName = record.getActionName();
    if (_view && !actionName.empty() && !_state.getBottomCards().empty()) {
        const int movingCardId = _state.getBottomCards().back().getCardId();
        const cocos2d::Vec2 targetPos = _view->resolveCardPosition(previousState, movingCardId);
        if (_view->animateCardMove(movingCardId, targetPos, 0.18f, [this, previousState]() mutable {
                _state.deserialize(previousState.serialize());
                refreshView("Undo restored");
            })) {
            return;
        }
    }

    _state.deserialize(record.getPayload());
    refreshView("Undo restored");
}

const GameStateModel& GameController::getState() const { return _state; }

void GameController::pushUndoRecord(const std::string& actionName) {
    UndoRecordModel record;
    record.setActionName(actionName);
    record.setPayload(_state.serialize());
    _state.undoRecords().push_back(record);
}

CardModel* GameController::findCardById(int cardId) {
    for (auto& card : _state.mainCards()) if (card.getCardId() == cardId) return &card;
    for (auto& card : _state.bottomCards()) if (card.getCardId() == cardId) return &card;
    for (auto& card : _state.reserveCards()) if (card.getCardId() == cardId) return &card;
    return nullptr;
}

CardModel* GameController::findMainCardById(int cardId) {
    for (auto& card : _state.mainCards()) if (card.getCardId() == cardId) return &card;
    return nullptr;
}

CardModel* GameController::findReserveCardById(int cardId) {
    for (auto& card : _state.reserveCards()) if (card.getCardId() == cardId) return &card;
    return nullptr;
}

bool GameController::isVisibleReserveCard(int cardId) const {
    return !_state.getReserveCards().empty() && _state.getReserveCards().back().getCardId() == cardId;
}

bool GameController::isPlayableMainCard(int cardId) const {
    const CardModel* current = nullptr;
    for (const auto& card : _state.getMainCards()) {
        if (card.getCardId() == cardId) {
            current = &card;
            break;
        }
    }
    if (!current) {
        return false;
    }

    for (const auto& card : _state.getMainCards()) {
        if (card.getCardId() == cardId || card.isRemoved()) {
            continue;
        }
        if (card.getPosY() < current->getPosY() &&
            std::abs(card.getPosX() - current->getPosX()) < GameConfig::kCardWidth &&
            (current->getPosY() - card.getPosY()) < GameConfig::kCardHeight * 1.2f) {
            return false;
        }
    }
    return true;
}

void GameController::unlockCoveredCards() {
    auto& cards = _state.mainCards();
    if (cards.size() >= 3) {
        if (cards[0].isRemoved()) cards[1].setFaceUp(true);
        if (cards[1].isRemoved()) cards[2].setFaceUp(true);
    }
    if (cards.size() >= 6) {
        if (cards[3].isRemoved()) cards[4].setFaceUp(true);
        if (cards[4].isRemoved()) cards[5].setFaceUp(true);
    }
}

void GameController::animateMove(int cardId, const cocos2d::Vec2& to, float duration) {
    if (_view) {
        _view->animateCardMove(cardId, to, duration);
    }
}

cocos2d::Vec2 GameController::resolveCardPosition(int cardId) const {
    if (_view) {
        return _view->resolveCardPosition(_state, cardId);
    }
    return cocos2d::Vec2::ZERO;
}

void GameController::refreshView(const std::string& message) {
    if (_view) {
        _view->render(_state);
        _view->showMessage(message);
    }
}
