#pragma once
#include "../Configs/Loaders/LevelConfigLoader.h"
#include "../Services/GameModelGenerator.h"
#include "../Models/GmaeModel.h"
#include "../Views/GameView.h"
#include "../Managers/CardLayoutManager.h"
#include "../Utils/AnimationUtils.h"
#include <memory>

/**
* @class GameControllers
* @brief: 负责游戏逻辑控制和游戏视图交互
* @duty: 负责游戏逻辑控制和游戏视图交互
* @usage: 负责游戏逻辑控制和游戏视图交互
**/

class GameControllers
{
public:
    GameControllers();


    /**
    * @function: loadAndStartLevel
    * @brief: 加载指定ID的关卡配置并启动关卡
    * @param: levelId: 关卡ID，用于加载对应关卡的配置数据
    * @return: void
    **/
    void loadAndStartLevel(INT levelId);

    /**
    * @function: getGameView
    * @brief: 获取游戏视图节点指针，用于外部访问游戏视图
    * @return: Node* - 游戏视图根节点（GameView实例）
    **/
    Node* getGameView() { return _gameView; }

    /**
    * @function: undo
    * @brief: 执行游戏回退操作，恢复到上一步的卡牌状态
    * @return: void
    **/
    void undo();

private:
    /**
    * @var: _layoutMgr
    * @brief: 卡牌布局管理器智能指针，负责卡牌节点的位置更新与批量布局
    **/
    GameModel _gameModel;

    /**
    * @var: _layoutMgr
    * @brief: 卡牌布局管理器智能指针，负责卡牌节点的位置更新与批量布局
    **/
    std::unique_ptr<CardLayoutManager> _layoutMgr;

    /**
    * @var: _gameView
    * @brief: 游戏视图指针，指向游戏视图根节点，用于逻辑层与视图层的交互
    **/
    GameView* _gameView = nullptr;

    void onCardClicked(const CardModel& cardModel);

    // 新加的简单函数
    void handleStackCardClick(const CardModel& cardModel);
    void handlePlayfieldCardClick(const CardModel& cardModel);

    /**
    * @struct: UndoRecord
    * @brief: 回退记录结构体，存储单次操作的卡牌信息与位置变更
    **/
    struct UndoRecord {
        CardFaceType face;
        CardSuitType suit;
        Vec2 fromPosition;
        Vec2 toPosition;
    };
    std::vector<UndoRecord> _undoHistory;

    /**
    * @function: findCardView
    * @brief: 重载函数-根据卡牌面值和花色查找对应的卡牌视图（全局查找）
    * @param: face: 卡牌面值；suit: 卡牌花色
    * @return: CardView* - 匹配的卡牌视图指针，未找到则返回nullptr
    **/
    CardView* findCardView(CardFaceType face, CardSuitType suit);

    /**
    * @function: findCardView
    * @brief: 重载函数-根据卡牌面值、花色和区域类型查找对应的卡牌视图
    * @param: face: 卡牌面值；suit: 卡牌花色；isStackCard: 是否为手牌区卡牌（true-手牌区，false-主牌区）
    * @return: CardView* - 匹配的卡牌视图指针，未找到则返回nullptr
    **/
    CardView* findCardView(CardFaceType face, CardSuitType suit, bool isStackCard);

    /**
    * @function: handleMainCardToEmptyStack
    * @brief: 处理主牌区卡牌移动到空手牌区的逻辑
    * @param: mainCard: 待移动的主牌区卡牌数据模型指针；mainView: 待移动的主牌区卡牌视图指针
    * @return: void
    **/
    void handleMainCardToEmptyStack(CardModel* mainCard, CardView* mainView);

    /**
    * @function: isFaceMatch
    * @brief: 校验两张卡牌的面值是否匹配（用于卡牌移动/消除规则判断）
    * @param: value1: 第一张卡牌的面值数值；value2: 第二张卡牌的面值数值
    * @return: bool - 面值匹配返回true，否则返回false
    **/
    bool isFaceMatch(int value1, int value2);
};