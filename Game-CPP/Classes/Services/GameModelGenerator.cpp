#include "GameModelGenerator.h"

GameModel GameModelGenerator::Generate(const LevelConfig& config)
{
	GameModel gameModel;

	for (const auto& staticCard : config.playfieldCards)
	{
		CardModel cardModel;
		cardModel.initFromStaticConfig(staticCard);
        gameModel.playfieldCards.push_back(cardModel);
	}

	for (const auto& staticCard : config.stackCards)
	{
        CardModel cardModel;
        cardModel.initFromStaticConfig(staticCard);
        gameModel.stackCards.push_back(cardModel);
	}

	printf("生成GameModel：主牌数量：%d 堆牌数量:%d \n", gameModel.playfieldCards.size(), gameModel.stackCards.size());

	return gameModel;
}