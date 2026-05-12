#include "managers/CardManager.h"

#include "platform/CCFileUtils.h"

#include <algorithm>
#include <cctype>
#include <sstream>

#include "json/document.h"

namespace {
int toInternalSuit(int configSuit) {
    switch (configSuit) {
    case 0: return 2; // clubs
    case 1: return 3; // diamonds
    case 2: return 1; // hearts
    case 3: return 0; // spades
    default: return 0;
    }
}

int toInternalRank(int configFace) {
    return configFace + 1;
}
}

LevelData CardManager::loadLevelData(const std::string& path) const {
    LevelData data;
    const auto content = cocos2d::FileUtils::getInstance()->getStringFromFile(path);
    if (content.empty()) {
        return data;
    }

    rapidjson::Document doc;
    if (doc.Parse(content.c_str()).HasParseError() || !doc.IsObject()) {
        return data;
    }

    int cardId = 1;
    auto readCards = [&](const char* key, std::vector<CardModel>& out) {
        if (!doc.HasMember(key) || !doc[key].IsArray()) return;
        for (const auto& item : doc[key].GetArray()) {
            if (!item.IsObject()) continue;
            const int face = item.HasMember("CardFace") ? item["CardFace"].GetInt() : 0;
            const int suit = item.HasMember("CardSuit") ? item["CardSuit"].GetInt() : 0;
            float x = 0.0f;
            float y = 0.0f;
            if (item.HasMember("Position") && item["Position"].IsObject()) {
                const auto& pos = item["Position"];
                if (pos.HasMember("x")) x = static_cast<float>(pos["x"].GetDouble());
                if (pos.HasMember("y")) y = static_cast<float>(pos["y"].GetDouble());
            }
            out.emplace_back(cardId++, toInternalSuit(suit), toInternalRank(face), false, x, y);
        }
    };

    readCards("Playfield", data.playfield);
    readCards("Stack", data.stack);
    return data;
}
