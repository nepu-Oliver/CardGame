#ifndef CARDGAME_GAMESCENE_H
#define CARDGAME_GAMESCENE_H

#include "cocos2d.h"

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    bool init() override;
    CREATE_FUNC(GameScene);
};

#endif // CARDGAME_GAMESCENE_H
