#pragma once
#include "cocos2d.h"
#include "CardView.h"
#include "../Configs/CardEnums.h"
#include "../Models/GmaeModel.h"
USING_NS_CC;

/**
* @class GameView
* @brief: 游戏视图根节点类，继承自Cocos2d-x Node，负责统筹游戏内所有视图元素的管理与渲染
* @duty: 初始化游戏视图结构（主牌区/手牌区）、管理卡牌视图的创建/添加/初始化、提供卡牌视图的全局访问接口
* @usage: 通过CREATE_FUNC创建实例，调用initCards初始化关卡卡牌视图，通过addCardView动态添加单张卡牌视图
**/
class GameView : public Node
{
public:
    /**
    * @function: CREATE_FUNC
    * @brief: Cocos2d-x 宏定义，生成GameView的默认创建方法（create()），包含内存分配与初始化逻辑
    * @return: GameView* - 初始化完成的游戏视图根节点指针
    **/
    CREATE_FUNC(GameView);

    /**
    * @function: addCardView
    * @brief: 创建并添加单张卡牌视图到指定区域（主牌区/手牌区）
    * @param: face: 卡牌面值；suit: 卡牌花色；pos: 卡牌在父节点中的位置坐标；isstackcard: 是否添加到手牌区（true-手牌区，false-主牌区）；zOrder: 卡牌渲染层级
    * @return: CardView* - 创建并添加完成的卡牌视图指针，失败返回nullptr
    **/
    CardView* addCardView(CardFaceType face, CardSuitType suit, const Vec2& pos, bool isstackcard, int zOrder);

    /**
    * @function: initCards
    * @brief: 根据游戏数据模型批量初始化所有卡牌视图
    * @param: gameModel: 游戏核心数据模型，包含主牌区/手牌区的卡牌数据集合
    * @return: void
    **/
    void initCards(const GameModel& gameModel);

    /**
    * @function: getAllCardViews
    * @brief: 获取当前游戏内所有卡牌视图的集合
    * @return: std::vector<CardView*> - 所有卡牌视图指针的集合
    **/
    std::vector<CardView*> getAllCardViews() { return _cardViews; }

    /**
    * @var: _playfield
    * @brief: 主牌区节点指针，作为主牌区所有卡牌视图的父节点，管理主牌区视图层级与布局
    **/
    Node* _playfield;

    /**
    * @var: _stack
    * @brief: 手牌区节点指针，作为手牌区所有卡牌视图的父节点，管理手牌区视图层级与布局
    **/
    Node* _stack;

private:
    /**
    * @var: _cardViews
    * @brief: 游戏内所有卡牌视图的集合，用于统一管理、遍历或批量操作卡牌视图
    **/
    std::vector<CardView*> _cardViews;

    /**
    * @function: init
    * @brief: 游戏视图初始化方法（重写Node的init），创建主牌区/手牌区节点，初始化视图基础结构
    * @return: bool - 初始化成功返回true，失败返回false
    **/
    bool init() override;
};