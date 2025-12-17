#include "LevelConfigLoader.h"

LevelConfig LevelConfigLoader::LoadLevelConfig(int levelID)
{
	LevelConfig levelConfig;
	string jsonPath = StringUtils::format("card_config_%d.json", levelID);
	json jsonRoot = JsonUtils::LoadJsonFile(jsonPath);
    if (jsonRoot.is_null()) return levelConfig;

    const Vec2 stackOffset(680,290);
    const float firstExtraOffset = 250.0f;
    const float perCardOffset = 120.0f;
    const float currentoffset = 0.0f;

    if (jsonRoot.contains("Playfield") && jsonRoot["Playfield"].is_array()) {
        for (const auto& cardJson : jsonRoot["Playfield"]) {
            
            levelConfig.playfieldCards.push_back(parseCardStaticConfig(cardJson));
        }
    }
    if (jsonRoot.contains("Stack") && jsonRoot["Stack"].is_array()) {
        const auto& stackArray = jsonRoot["Stack"];
        for (int i = 0; i < stackArray.size(); ++i) {
            const auto& cardjson = stackArray[i];
            Vec2 currentoffset = stackOffset;
            if (i > 0) {
                currentoffset.x -= firstExtraOffset + i * perCardOffset;
            }
            levelConfig.stackCards.push_back(parseCardStaticConfig(cardjson, currentoffset));

        }
    }
    printf("主牌数量:%d 底牌数量:%d\n",levelConfig.playfieldCards.size(),levelConfig.stackCards.size());
    return levelConfig;
}
CardStaticConfig LevelConfigLoader::parseCardStaticConfig(const json& cardJson,const Vec2& offset)
{
    CardStaticConfig cardConfig;
    int faceNum = cardJson.contains("CardFace") ? cardJson["CardFace"].get<int>() : -1;
    cardConfig.cardFace = (faceNum >= static_cast<int>(CardFaceType::CFT_ACE) && faceNum < static_cast<int>(CardFaceType::CFT_NUM_CARD_FACE_TYPE)) 
        ? static_cast<CardFaceType>((CardFaceType)faceNum) : (CardFaceType::CFT_NONE);

    int suitNum = cardJson.contains("CardSuit") ? cardJson["CardSuit"].get<int>() : -1;
    cardConfig.cardSuit = (suitNum >= static_cast<int>(CardSuitType::CST_CLUBS) && suitNum < static_cast<int>(CardSuitType::CST_NUM_CARD_SUIT_TYPE))
        ? static_cast<CardSuitType>((CardSuitType)suitNum) : (CardSuitType::CST_NONE);
    if (cardJson.contains("Position") && cardJson["Position"].is_object()) {
        cardConfig.position.x = cardJson["Position"]["x"].get<float>()+offset.x;
        cardConfig.position.y = cardJson["Position"]["y"].get<float>()+offset.y;
    }
    return cardConfig;
}
