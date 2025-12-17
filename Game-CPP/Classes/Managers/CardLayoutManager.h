#pragma once
#include "cocos2d.h"
#include "../Models/CardModel.h"
/**
* @class CardLayoutManager
* @brief: 卡牌布局管理类，负责卡牌节点的位置更新与批量布局排版
* @duty: 解析卡牌模型的位置信息，同步更新单个卡牌节点的显示位置；支持多卡牌节点的批量布局适配，确保卡牌在父节点中按预期排版
* @usage: 初始化布局管理器实例，调用接口更新单张卡牌位置或批量排版多张卡牌
**/
class CardLayoutManager {
public:
    CardLayoutManager() = default;

    /**
    * @function: updateCardPosition
    * @brief: 更新单张卡牌节点的显示位置
    * @param: cardModel: 卡牌数据模型（包含卡牌目标位置、尺寸等核心布局信息）
    * @param: node: 需要更新位置的卡牌节点（Cocos2d-x Node对象，如CardView实例）
    * @return: void
    **/
    void updateCardPosition(const CardModel& cardModel, Node* node);

    /**
    * @function: layoutCards
    * @brief: 批量布局多张卡牌节点，保证卡牌节点位置与数据模型一一匹配
    * @param: cardModels: 多张卡牌的数据模型集合（需包含每张卡牌的目标位置信息）
    * @param: nodes: 待布局的卡牌节点集合（数量、顺序需与cardModels严格对应）
    * @return: void
    **/
    void layoutCards(const std::vector<CardModel>& cardModels, const std::vector<Node*>& nodes);
};