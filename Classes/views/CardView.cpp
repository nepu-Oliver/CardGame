#include "views/CardView.h"

#include <string>

USING_NS_CC;

CardView* CardView::create(const CardModel& model, const Size& size) {
    auto view = new (std::nothrow) CardView();
    if (view && view->init(model, size)) {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool CardView::init(const CardModel& model, const Size& size) {
    if (!Node::init()) return false;
    _model = model;
    setContentSize(size);

    _background = LayerColor::create(Color4B(0, 0, 0, 0), static_cast<int>(size.width), static_cast<int>(size.height));
    _background->setIgnoreAnchorPointForPosition(false);
    _background->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    _background->setPosition(size.width * 0.5f, size.height * 0.5f);
    addChild(_background);

    _cardSprite = Sprite::create("res/card_general.png");
    if (_cardSprite) {
        _cardSprite->setPosition(size.width * 0.5f, size.height * 0.5f);
        _cardSprite->setScaleX(size.width / _cardSprite->getContentSize().width);
        _cardSprite->setScaleY(size.height / _cardSprite->getContentSize().height);
        addChild(_cardSprite, 1);
    }

    _suitSprite = Sprite::create();
    addChild(_suitSprite, 2);

    _numberSprite = Sprite::create();
    addChild(_numberSprite, 2);

    _label = Label::createWithSystemFont("", "Arial", 22);
    _label->setPosition(size.width * 0.5f, size.height * 0.5f);
    addChild(_label, 3);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [this](Touch* touch, Event*) {
        if (!isVisible()) return false;
        if (containsTouchPoint(touch->getLocation())) {
            if (_onClicked) _onClicked(_model.getCardId());
            return true;
        }
        return false;
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    refresh();
    return true;
}

void CardView::setModel(const CardModel& model) { _model = model; refresh(); }
void CardView::setSelected(bool selected) { _selected = selected; refresh(); }
void CardView::setOnClicked(const std::function<void(int)>& onClicked) { _onClicked = onClicked; }
int CardView::getCardId() const { return _model.getCardId(); }
void CardView::setFaceUp(bool faceUp) { _model.setFaceUp(faceUp); refresh(); }
void CardView::moveTo(const Vec2& position, float duration) { runAction(MoveTo::create(duration, position)); }

void CardView::refresh() {
    if (!_background || !_label) return;

    const bool active = !_model.isRemoved();
    _background->setColor(_selected ? Color3B(240, 210, 120) : Color3B(255, 255, 255));

    if (_cardSprite) {
        _cardSprite->setVisible(active);
        _cardSprite->setColor(_model.isFaceUp() ? Color3B::WHITE : Color3B(200, 200, 200));
        _cardSprite->setOpacity(_model.isFaceUp() ? 255 : 220);
    }

    if (!active) {
        if (_suitSprite) _suitSprite->setVisible(false);
        if (_numberSprite) _numberSprite->setVisible(false);
        _label->setString("X");
        return;
    }

    if (!_model.isFaceUp()) {
        if (_suitSprite) _suitSprite->setVisible(false);
        if (_numberSprite) _numberSprite->setVisible(false);
        _label->setString("");
        return;
    }

    const std::string suitPath = "res/suits/" + getSuitName() + ".png";
    const std::string colorName = isRedSuit() ? "red" : "black";
    const std::string numberPath = "res/number/big_" + colorName + "_" + getRankName() + ".png";

    bool hasSuit = false;
    bool hasNumber = false;
    if (_suitSprite) {
        hasSuit = _suitSprite->initWithFile(suitPath);
        _suitSprite->setVisible(hasSuit);
        if (hasSuit) {
            _suitSprite->setPosition(getContentSize().width * 0.5f, getContentSize().height * 0.38f);
            _suitSprite->setScale(0.5f);
        }
    }
    if (_numberSprite) {
        hasNumber = _numberSprite->initWithFile(numberPath);
        _numberSprite->setVisible(hasNumber);
        if (hasNumber) {
            _numberSprite->setPosition(getContentSize().width * 0.5f, getContentSize().height * 0.75f);
            _numberSprite->setScale(0.45f);
        }
    }

    if (hasSuit && hasNumber) {
        _label->setString("");
    } else {
        _label->setString("R:" + std::to_string(_model.getRank()) + "\nS:" + std::to_string(_model.getSuit()));
    }
}

bool CardView::containsTouchPoint(const Vec2& location) const {
    return getBoundingBox().containsPoint(location);
}

std::string CardView::getSuitName() const {
    switch (_model.getSuit()) {
    case 0: return "spade";
    case 1: return "heart";
    case 2: return "club";
    case 3: return "diamond";
    default: return "spade";
    }
}

std::string CardView::getRankName() const {
    switch (_model.getRank()) {
    case 1: return "A";
    case 11: return "J";
    case 12: return "Q";
    case 13: return "K";
    default: return std::to_string(_model.getRank());
    }
}

bool CardView::isRedSuit() const {
    return _model.getSuit() == 1 || _model.getSuit() == 3;
}
