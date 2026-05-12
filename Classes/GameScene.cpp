#include "GameScene.h"

#include "controllers/GameController.h"
#include "views/GameView.h"

USING_NS_CC;

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) return false;

    auto view = GameView::create();
    auto controller = new GameController();
    controller->attachView(view);
    controller->startNewGame();
    addChild(view);
    setUserData(controller);
    return true;
}
