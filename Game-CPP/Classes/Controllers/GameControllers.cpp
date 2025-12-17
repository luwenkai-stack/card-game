#include <iostream>
#include "GameControllers.h"
#include "cocos2d.h"
#include <algorithm>

USING_NS_CC;
// 新增：手牌区 Tag 偏移量，确保和主牌区 Tag 不重复
const int STACK_CARD_TAG_OFFSET = 10000;
// 辅助函数：获取花色名称
static std::string getSuitName(CardSuitType suit) {
    switch (suit) {
    case CardSuitType::CST_CLUBS: return "梅花";
    case CardSuitType::CST_DIAMONDS: return "方块";
    case CardSuitType::CST_HEARTS: return "红桃";
    case CardSuitType::CST_SPADES: return "黑桃";
    default: return "未知";
    }
}
static int getCardTag(CardSuitType suit, CardFaceType face, bool isStackCard) {
    int baseTag = static_cast<int>(suit) * 100 + static_cast<int>(face);
    return isStackCard ? (baseTag + STACK_CARD_TAG_OFFSET) : baseTag;
}
// 辅助函数：获取面值名称
static std::string getFaceName(CardFaceType face) {
    auto it = FaceName.find(face);
    if (it != FaceName.end()) {
        return it->second;
    }

    // 数字牌：2-10
    int value = static_cast<int>(face) + 1; // CFT_ACE=0对应A=1
    if (value >= 2 && value <= 10) {
        return std::to_string(value);
    }

    return "未知";
}



GameControllers::GameControllers()
{
    _layoutMgr = std::make_unique<CardLayoutManager>();
    _gameView = GameView::create();
}

// 查找卡牌视图
CardView* GameControllers::findCardView(CardFaceType face, CardSuitType suit) {
    auto cardViews = _gameView->getAllCardViews();
    int targetTag = (int)suit * 100 + (int)face;

    for (auto view : cardViews) {
        if (view->getTag() == targetTag) {
            return view;
        }
    }
    return nullptr;
}

CardView* GameControllers::findCardView(CardFaceType face, CardSuitType suit, bool isStackCard) {
    auto cardViews = _gameView->getAllCardViews();
    int baseTag = (int)suit * 100 + (int)face;
    // 根据区域计算目标 Tag
    int targetTag = isStackCard ? (baseTag + STACK_CARD_TAG_OFFSET) : baseTag;

    for (auto view : cardViews) {
        if (view->getTag() == targetTag) {
            return view;
        }
    }
    printf("未找到卡牌视图：%s %s，区域=%s，目标Tag=%d\n",
        getSuitName(suit).c_str(), getFaceName(face).c_str(),
        isStackCard ? "手牌" : "主牌", targetTag);
    return nullptr;
}

// 点数差1判断
bool GameControllers::isFaceMatch(int value1, int value2) {
    return abs(value1 - value2) == 1;
}

void GameControllers::loadAndStartLevel(INT levelId)
{
    LevelConfig leveConfig = LevelConfigLoader::LoadLevelConfig(levelId);
    if (leveConfig.playfieldCards.empty()) {
        printf("关卡配置为空\n");
        return;
    }

    _gameModel = GameModelGenerator::Generate(leveConfig);
    _gameModel.currentLevelId = levelId;

    // 清空回退历史
    _undoHistory.clear();

    // ========== 加载主牌区 ==========
    for (size_t i = 0; i < _gameModel.playfieldCards.size(); i++) {
        const auto& cardModel = _gameModel.playfieldCards[i];
        if (cardModel.cardFace == CardFaceType::CFT_NONE || cardModel.cardSuit == CardSuitType::CST_NONE)
            continue;

        auto cardView = _gameView->addCardView(cardModel.cardFace, cardModel.cardSuit, cardModel.position, false, 1);
        int cardId = (int)cardModel.cardSuit * 100 + (int)cardModel.cardFace;
        cardView->setTag(cardId);
        cardView->setOnClickCallback([this, cardModel]() {
            int tag = getCardTag(cardModel.cardSuit, cardModel.cardFace);
            this->onCardClicked(cardModel);
            });

        printf("主牌加载：%s %s 位置=(%.0f,%.0f)\n",
            getSuitName(cardModel.cardSuit).c_str(),
            getFaceName(cardModel.cardFace).c_str(),
            cardModel.position.x, cardModel.position.y);
    }

    // ========== 加载手牌区 ==========
    size_t zOrder = _gameModel.stackCards.size();
    for (size_t i = 0; i < _gameModel.stackCards.size(); i++) {
        const auto& cardModel = _gameModel.stackCards[i];
        if (cardModel.cardFace == CardFaceType::CFT_NONE || cardModel.cardSuit == CardSuitType::CST_NONE)
            continue;

        int baseTag = (int)cardModel.cardSuit * 100 + (int)cardModel.cardFace;
        auto cardView = _gameView->addCardView(cardModel.cardFace, cardModel.cardSuit, cardModel.position, true, zOrder - i);
        int cardId = baseTag + STACK_CARD_TAG_OFFSET;
        cardView->setTag(cardId);
        cardView->setOnClickCallback([this, cardModel]() {
            printf("点击回调 - 卡牌：%s %s，tag=%d\n",
                getSuitName(cardModel.cardSuit).c_str(),
                getFaceName(cardModel.cardFace).c_str(),
                (int)cardModel.cardSuit * 100 + (int)cardModel.cardFace);
            this->onCardClicked(cardModel);
            });

        printf("手牌加载[%zu]：%s %s，位置=(%.0f,%.0f)\n",
            i,
            getSuitName(cardModel.cardSuit).c_str(),
            getFaceName(cardModel.cardFace).c_str(),
            cardModel.position.x, cardModel.position.y);
    }

    printf("关卡加载完成，手牌数量=%zu，主牌数量=%zu\n",
        _gameModel.stackCards.size(),
        _gameModel.playfieldCards.size());
}

// 点击事件入口
void GameControllers::onCardClicked(const CardModel& cardModel)
{
    printf("\n=== 卡牌点击 ===\n");
    printf("点击的牌：%s %s\n",
        getSuitName(cardModel.cardSuit).c_str(),
        getFaceName(cardModel.cardFace).c_str());
    printf("点击的卡牌的坐标：(%.0f,%.0f)\n", cardModel.position.x, cardModel.position.y);

    // 判断是手牌区还是主牌区
    bool isStackCard = false;
    for (const auto& card : _gameModel.stackCards) {
        if (card.cardFace == cardModel.cardFace && card.cardSuit == cardModel.cardSuit) {
            isStackCard = true;
            break;
        }
    }

    if (isStackCard) {
        printf("这是一张手牌区的牌\n");
        handleStackCardClick(cardModel);
    }
    else {
        printf("这是一张主牌区的牌\n");
        handlePlayfieldCardClick(cardModel);
    }
}

// 需求1：手牌区点击 - 与顶牌交换位置
void GameControllers::handleStackCardClick(const CardModel& cardModel)
{
    std::vector<CardView*> matchingViews;
    auto cardViews = _gameView->getAllCardViews();

    int targetTag = getCardTag(cardModel.cardSuit, cardModel.cardFace, true);
    printf("当前所有卡牌数量：%zu\n", cardViews.size());
    for (auto view : cardViews) {
        printf("卡牌tag=%d，父节点=%s\n",
            view->getTag(),
            view->getParent() ? view->getParent()->getName().c_str() : "null");
    }
    for (auto view : cardViews) {
        if (view->getTag() == targetTag) {
            // 检查父节点，确认是否在手牌区
            auto parent = view->getParent();
            printf("父节点：%s\n", parent ? parent->getName().c_str() : "null");
            if (parent && parent->getName() == "stack") {  // 需要给节点设置名称
                matchingViews.push_back(view);
            }
        }
    }

    if (matchingViews.empty()) {
        printf("错误：未在手牌区找到点击的卡牌视图\n");
        return;
    }

    // 如果有多个相同牌，选择zOrder最高的（最上面的）
    CardView* clickedView = nullptr;
    int highestZ = -9999;
    for (auto view : matchingViews) {
        if (view->getZOrder() > highestZ) {
            highestZ = view->getZOrder();
            clickedView = view;
        }
    }

    if (!clickedView) {
        printf("错误：未能选择正确的卡牌视图\n");
        return;
    }

    // 2. 找到点击的牌在手牌区中的模型（非const引用）
    CardModel* clickedCardModel = nullptr;
    for (auto& card : _gameModel.stackCards) {
        if (card.cardFace == cardModel.cardFace && card.cardSuit == cardModel.cardSuit) {
            clickedCardModel = &card;
            break;
        }
    }

    if (!clickedCardModel) {
        printf("错误：未在手牌区模型中找到这张牌\n");
        return;
    }

    // 3. 找到顶牌（x坐标最大的手牌区牌）
    float maxX = -1;
    CardModel* topCardModel = nullptr;

    for (auto& card : _gameModel.stackCards) {
        if (card.position.x > maxX) {
            maxX = card.position.x;
            topCardModel = &card;
        }
    }

    if (!topCardModel) {
        printf("错误：未找到顶牌\n");
        return;
    }

    printf("顶牌：%s %s，位置=(%.0f,%.0f)\n",
        getSuitName(topCardModel->cardSuit).c_str(),
        getFaceName(topCardModel->cardFace).c_str(),
        topCardModel->position.x, topCardModel->position.y);

    // 4. 如果点击的就是顶牌，不处理
    if (clickedCardModel->cardFace == topCardModel->cardFace &&
        clickedCardModel->cardSuit == topCardModel->cardSuit) {
        printf("点击的是顶牌，不需要交换\n");
        return;
    }

    printf("开始交换：%s %s ↔ %s %s\n",
        getSuitName(clickedCardModel->cardSuit).c_str(),
        getFaceName(clickedCardModel->cardFace).c_str(),
        getSuitName(topCardModel->cardSuit).c_str(),
        getFaceName(topCardModel->cardFace).c_str());

    // 5. 找到顶牌的视图
    CardView* topView = findCardView(topCardModel->cardFace, topCardModel->cardSuit, true);
    if (!topView) {
        printf("错误：未找到顶牌视图\n");
        return;
    }

    // 6. 记录回退信息
    UndoRecord record1;
    record1.face = clickedCardModel->cardFace;
    record1.suit = clickedCardModel->cardSuit;
    record1.fromPosition = clickedCardModel->position;
    record1.toPosition = topCardModel->position;
    _undoHistory.push_back(record1);

    UndoRecord record2;
    record2.face = topCardModel->cardFace;
    record2.suit = topCardModel->cardSuit;
    record2.fromPosition = topCardModel->position;
    record2.toPosition = clickedCardModel->position;
    _undoHistory.push_back(record2);

    // 7. 交换位置（直接交换坐标）
    Vec2 clickedPos = clickedCardModel->position;
    Vec2 topPos = topCardModel->position;

    // 交换模型中的位置
    clickedCardModel->position = topPos;
    topCardModel->position = clickedPos;

    // 动画交换视图位置
    AnimationUtils::playMoveTo(clickedView, topPos, 0.5f, nullptr);
    AnimationUtils::playMoveTo(topView, clickedPos, 0.5f, nullptr);

    printf("交换完成！\n");
    printf("现在顶牌是：%s %s，位置=(%.0f,%.0f)\n",
        getSuitName(topCardModel->cardSuit).c_str(),
        getFaceName(topCardModel->cardFace).c_str(),
        topCardModel->position.x, topCardModel->position.y);
}

// 需求2：主牌区点击 - 检查与顶牌点数差1
void GameControllers::handlePlayfieldCardClick(const CardModel& cardModel)
{
    printf("处理主牌区点击\n");

    // 1. 找到点击的卡牌视图和模型
    CardView* clickedView = findCardView(cardModel.cardFace, cardModel.cardSuit);
    if (!clickedView) {
        printf("错误：未找到点击的卡牌视图\n");
        return;
    }
    printf("点击的卡牌坐标:(%.0f,%.0f)\n", cardModel.position.x, cardModel.position.y);
    // 2. 找到点击的牌在主牌区中的模型（非const引用）
    CardModel* clickedCardModel = nullptr;
    for (auto& card : _gameModel.playfieldCards) {
        if (card.cardFace == cardModel.cardFace && card.cardSuit == cardModel.cardSuit) {
            clickedCardModel = &card;
            break;
        }
    }

    if (!clickedCardModel) {
        printf("错误：未在主牌区模型中找到这张牌\n");
        return;
    }

    // 3. 找到顶牌（x坐标最大的手牌区牌）
    float maxX = -1;
    CardModel* topCardModel = nullptr;
    for (auto& card : _gameModel.stackCards) {
        if (card.position.x > maxX) {
            maxX = card.position.x;
            topCardModel = &card;
        }
    }

    // 4. 处理手牌区为空的情况（直接成为顶牌）
    if (!topCardModel) {
        printf("手牌区为空，主牌直接成为顶牌\n");
        handleMainCardToEmptyStack(clickedCardModel, clickedView);
        return;
    }

    // 5. 转换卡牌面值为数值（A=1, 2=2, ..., K=13）
    auto getFaceValue = [](CardFaceType face) {
        return static_cast<int>(face) + 1; // 利用枚举顺序直接转换
        };
    int mainCardValue = getFaceValue(clickedCardModel->cardFace);
    int topCardValue = getFaceValue(topCardModel->cardFace);

    // 6. 检查点数差是否为1
    if (!isFaceMatch(mainCardValue, topCardValue)) {
        printf("匹配失败：主牌%d与顶牌%d点数差不为1\n", mainCardValue, topCardValue);
        return;
    }

    // 7. 匹配成功：移动主牌覆盖顶牌
    printf("匹配成功：主牌%d覆盖顶牌%d\n", mainCardValue, topCardValue);

    // 记录原顶牌信息用于回退
    CardModel oldTopCard = *topCardModel;

    // 8. 记录回退信息
    UndoRecord mainCardRecord;
    mainCardRecord.face = clickedCardModel->cardFace;
    mainCardRecord.suit = clickedCardModel->cardSuit;
    mainCardRecord.fromPosition = clickedCardModel->position;
    mainCardRecord.toPosition = topCardModel->position;
    _undoHistory.push_back(mainCardRecord);

    UndoRecord topCardRecord;
    topCardRecord.face = topCardModel->cardFace;
    topCardRecord.suit = topCardModel->cardSuit;
    topCardRecord.fromPosition = topCardModel->position;
    topCardRecord.toPosition = Vec2(-1, -1); // 标记为被覆盖移除
    _undoHistory.push_back(topCardRecord);

    // 9. 移动主牌到顶牌位置（带动画）
    Vec2 targetPos = topCardModel->position;
    clickedCardModel->position = targetPos;
    AnimationUtils::playMoveTo(clickedView, targetPos, 0.5f, [this, oldTopCard, clickedCardModel, clickedView]() {
        // 10. 动画结束后执行覆盖逻辑
        // 10.1 移除原顶牌（视图+模型）
        CardView* topView = findCardView(oldTopCard.cardFace, oldTopCard.cardSuit, true);
        if (topView) {
            topView->removeFromParent();
        }
        _gameModel.stackCards.erase(
            std::remove_if(_gameModel.stackCards.begin(), _gameModel.stackCards.end(),
                [&](const CardModel& card) {
                    return card.cardFace == oldTopCard.cardFace &&
                        card.cardSuit == oldTopCard.cardSuit;
                }),
            _gameModel.stackCards.end());

        // 10.2 将主牌从主牌区移除，添加到手牌区
        _gameModel.playfieldCards.erase(
            std::remove_if(_gameModel.playfieldCards.begin(), _gameModel.playfieldCards.end(),
                [clickedCardModel](const CardModel& card) {
                    return card.cardFace == clickedCardModel->cardFace &&
                        card.cardSuit == clickedCardModel->cardSuit;
                }),
            _gameModel.playfieldCards.end());

        // 10.3 更新主牌属性为手牌（修改Tag并添加到手牌区节点）
        int baseTag = (int)clickedCardModel->cardSuit * 100 + (int)clickedCardModel->cardFace;
        clickedView->setTag(baseTag + STACK_CARD_TAG_OFFSET);
        clickedView->retain();
        clickedView->removeFromParent();
        _gameView->_stack->addChild(clickedView); // 移动到手牌区节点
        clickedView->release();

        // 10.4 添加到手牌模型列表（成为新顶牌）
        _gameModel.stackCards.insert(_gameModel.stackCards.begin(), *clickedCardModel);

        printf("覆盖完成：新顶牌为%s%s\n",
            getSuitName(clickedCardModel->cardSuit).c_str(),
            getFaceName(clickedCardModel->cardFace).c_str());
        });
}

// 辅助函数：处理主牌区卡牌移动到空手牌区
void GameControllers::handleMainCardToEmptyStack(CardModel* mainCard, CardView* mainView)
{
    Vec2 targetPos = Vec2(680, 290); // 空手牌区默认顶牌位置

    // 记录回退信息
    UndoRecord record;
    record.face = mainCard->cardFace;
    record.suit = mainCard->cardSuit;
    record.fromPosition = mainCard->position;
    record.toPosition = targetPos;
    _undoHistory.push_back(record);

    // 移动动画
    mainCard->position = targetPos;
    AnimationUtils::playMoveTo(mainView, targetPos, 0.5f, [this, mainCard, mainView]() {
        // 从主牌区移除
        _gameModel.playfieldCards.erase(
            std::remove_if(_gameModel.playfieldCards.begin(), _gameModel.playfieldCards.end(),
                [mainCard](const CardModel& card) {
                    return card.cardFace == mainCard->cardFace &&
                        card.cardSuit == mainCard->cardSuit;
                }),
            _gameModel.playfieldCards.end());

        // 更新为手牌属性
        int baseTag = (int)mainCard->cardSuit * 100 + (int)mainCard->cardFace;
        mainView->setTag(baseTag + STACK_CARD_TAG_OFFSET);
        mainView->retain();
        mainView->removeFromParent();
        _gameView->_stack->addChild(mainView);
        mainView->release();

        // 添加到手牌区
        _gameModel.stackCards.push_back(*mainCard);
        printf("主牌成为初始顶牌\n");
        });
}

void GameControllers::undo()
{
    if (_undoHistory.empty()) {
        printf("没有可回退的操作\n");
        return;
    }

    printf("\n=== 执行回退 ===\n");

    // 一次操作可能产生2条记录（如交换牌），需成对回退
    int steps = 1;
    // 判断最后一条记录是否属于交换操作（交换会产生2条连续记录）
    if (_undoHistory.size() >= 2) {
        auto last = _undoHistory.back();
        auto prev = _undoHistory[_undoHistory.size() - 2];
        if (last.fromPosition == prev.toPosition && last.toPosition == prev.fromPosition) {
            steps = 2; // 交换操作，回退2条记录
        }
    }

    // 批量处理回退记录
    for (int i = 0; i < steps && !_undoHistory.empty(); ++i) {
        UndoRecord record = _undoHistory.back();
        _undoHistory.pop_back();

        // 找到对应的卡牌视图
        CardView* cardView = findCardView(record.face, record.suit);
        if (cardView) {
            // 使用 AnimationUtils 统一管理动画（见步骤2）
            AnimationUtils::playMoveTo(cardView, record.fromPosition, 0.5f, nullptr);

            // 更新模型位置（同时检查主牌区和手牌区）
            auto updateModelPos = [&](std::vector<CardModel>& cards) {
                for (auto& card : cards) {
                    if (card.cardFace == record.face && card.cardSuit == record.suit) {
                        card.position = record.fromPosition;
                        break;
                    }
                }
                };
            updateModelPos(_gameModel.stackCards);
            updateModelPos(_gameModel.playfieldCards);

            printf("回退：%s %s 从(%.0f,%.0f)移回(%.0f,%.0f)\n",
                getSuitName(record.suit).c_str(),
                getFaceName(record.face).c_str(),
                record.toPosition.x, record.toPosition.y,
                record.fromPosition.x, record.fromPosition.y);
        }
    }

    printf("回退完成，剩余记录：%zu\n", _undoHistory.size());
}