#pragma once
#include "cocos2d.h"
#include "../Configs/CardEnums.h"
#include "../Configs/Models/LevelConfig.h"

/**
* @class CardModel
* @brief: 卡牌数据模型类，存储单张卡牌的核心属性与状态
* @duty: 封装卡牌的面值、花色、位置、选中状态、可见性等数据，提供从静态配置初始化卡牌的接口
* @usage: 初始化卡牌实例后，可通过initFromStaticConfig加载配置数据，或直接修改属性更新卡牌状态
**/
class CardModel {
public:
    /**
    * @var: cardFace
    * @brief: 卡牌面值（如A、2、K等），默认值为CFT_NONE（无面值）
    **/
    CardFaceType cardFace = CardFaceType::CFT_NONE;

    /**
    * @var: cardSuit
    * @brief: 卡牌花色（如梅花、方块、红桃、黑桃），默认值为CST_NONE（无花色）
    **/
    CardSuitType cardSuit = CardSuitType::CST_NONE;

    /**
    * @var: position
    * @brief: 卡牌在节点中的位置坐标（Cocos2d-x Vec2类型），默认值为Vec2::ZERO（原点）
    **/
    Vec2 position = Vec2::ZERO;

    /**
    * @var: isSelected
    * @brief: 卡牌选中状态标识，true表示卡牌被选中，false表示未选中，默认值为false
    **/
    bool isSelected = false;

    /**
    * @var: isVisible
    * @brief: 卡牌可见性标识，true表示卡牌显示，false表示卡牌隐藏，默认值为true
    **/
    bool isVisible = true;

    /**
    * @function: initFromStaticConfig
    * @brief: 从卡牌静态配置初始化卡牌模型的核心属性
    * @param: config: 卡牌静态配置对象（包含面值、花色、位置等预设数据）
    * @return: void
    **/
    void initFromStaticConfig(const CardStaticConfig config) {
        cardFace = config.cardFace;
        cardSuit = config.cardSuit;
        position = config.position;
    }
};