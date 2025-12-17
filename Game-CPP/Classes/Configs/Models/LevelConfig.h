#pragma once
#include "cocos2d.h"
#include <vector>
#include <string>
#include "../CardEnums.h"

USING_NS_CC;
/**
* @struct CardStaticConfig
* @brief: 将关卡配置文件中解析出来的卡牌单张存储
* @duty: 存储单张牌的静态配置
* @usage: 用于接收关卡配置文件中的数据
*/
struct CardStaticConfig {
	CardFaceType cardFace = CardFaceType::CFT_NONE;
	CardSuitType cardSuit = CardSuitType::CST_NONE;
	Vec2 position = Vec2::ZERO;
};
/**
* @struct LevelConfig
* @brief: 用动态数组成员组存储关卡配置文件中解析出来的卡牌
* @duty: 存储多张牌的静态配置
* @usage: 用于接收关卡配置文件中的数据
*/
struct LevelConfig {
	//主牌堆
	std::vector<CardStaticConfig> playfieldCards;
	//底牌堆
	std::vector<CardStaticConfig> stackCards;
};

