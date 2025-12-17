#pragma once
#include "CardModel.h"
#include <vector>

/**
* @class GameModel
* @brief: 游戏核心数据模型类，存储当前游戏关卡的全局状态与卡牌数据
* @duty: 管理当前关卡ID、主牌区卡牌集合、手牌区卡牌集合，维护游戏运行过程中的核心数据状态
* @usage: 游戏初始化时生成实例，通过访问成员变量获取/修改关卡及卡牌数据
**/
class GameModel {
public:
    /**
    * @var: currentLevelId
    * @brief: 当前加载的关卡ID，默认值为0（未加载关卡状态）
    **/
    int currentLevelId = 0;

    /**
    * @var: playfieldCards
    * @brief: 主牌区卡牌数据模型集合，存储所有位于主牌区的卡牌信息（面值、花色、位置、状态等）
    **/
    std::vector<CardModel> playfieldCards;

    /**
    * @var: stackCards
    * @brief: 手牌区卡牌数据模型集合，存储所有位于手牌区的卡牌信息（面值、花色、位置、状态等）
    **/
    std::vector<CardModel> stackCards;
};