#include "GameView.h"
CardView* GameView::addCardView(CardFaceType face, CardSuitType suit, const Vec2& pos, bool isstackcard,int zOrder)
{
	auto cardView = CardView::create(face, suit);
	if (cardView) {
		Node* target = isstackcard ? _stack : _playfield;
		Vec2 adjustedPos = pos;
		printf("添加卡牌到父节点：%s（isstackcard=%d）\n",
			isstackcard ? "stack" : "playfield",
			isstackcard);
		if (!isstackcard) {
			// 假设传入的pos是相对于整个GameView的坐标
			// 而_playfield节点在(0, 580)，所以需要减去580
			adjustedPos.y -= 580;
		}
		// 打印卡牌锚点和实际渲染偏移
		printf("卡牌锚点：(%.1f,%.1f)，尺寸：(%.0f,%.0f)\n",
			cardView->getAnchorPoint().x, cardView->getAnchorPoint().y,
			cardView->getContentSize().width, cardView->getContentSize().height);
		// 计算锚点导致的渲染偏移（逻辑位置 → 渲染位置）
		float offsetX = cardView->getPositionX() - cardView->getContentSize().width * cardView->getAnchorPoint().x;
		float offsetY = cardView->getPositionY() - cardView->getContentSize().height * cardView->getAnchorPoint().y;
		printf("锚点导致的渲染偏移：X=%.0f, Y=%.0f\n", offsetX, offsetY);
		cardView->setPosition(adjustedPos);
		cardView->setPosition(pos);
		printf("pos:%f,%f\n", pos.x, pos.y);
		cardView->setAnchorPoint(Vec2(0.5f, 0.5f));
		cardView->setZOrder(zOrder);
        target->addChild(cardView);
		_cardViews.push_back(cardView);
		printf("卡牌背景创建成功\n");
	}
	else {
        printf("卡牌背景创建失败\n");
	}

    return cardView;
}
void GameView::initCards(const GameModel& gameModel)
{
	this->removeAllChildren();
	_cardViews.clear();
	for (const auto& cardModel : gameModel.playfieldCards) 
		addCardView(cardModel.cardFace, cardModel.cardSuit, cardModel.position, false,0);
	
	size_t zOrder = gameModel.stackCards.size();
	for (const auto& cardModel : gameModel.stackCards) {
		addCardView(cardModel.cardFace, cardModel.cardSuit, cardModel.position, true, zOrder);
        zOrder--;
	}
}
bool GameView::init()
{
	if(!Node::init()) return false;

	this->setContentSize(Size(1080,2080));
	this->setAnchorPoint(Vec2(0, 0));

	_playfield = Node::create();
	_playfield->setContentSize(Size(1080, 1500)); // 主牌区尺寸：1080*1500
	_playfield->setAnchorPoint(Vec2(0, 0)); // 锚点左下角
	_playfield->setPosition(Vec2(0, 580)); // 主牌区y坐标=580（底部对齐手牌区顶部）
	_playfield->setName("playfield");
	this->addChild(_playfield);

	// ========== 修复手牌区：锚点+坐标校准 ==========
	_stack = Node::create();
	_stack->setContentSize(Size(1080, 580)); // 手牌区尺寸：1080*580
	_stack->setAnchorPoint(Vec2(0, 0)); // 锚点左下角
	_stack->setPosition(Vec2(0, 0)); // 手牌区y坐标=0（底部对齐屏幕）
	_stack->setName("stack");
	this->addChild(_stack);

	// 背景层尺寸匹配父节点（避免背景全屏）
	auto playfieldBg = LayerColor::create(Color4B(50, 50, 50, 100), _playfield->getContentSize().width, _playfield->getContentSize().height);
	_playfield->addChild(playfieldBg);
	auto stackBg = LayerColor::create(Color4B(80, 80, 80, 100), _stack->getContentSize().width, _stack->getContentSize().height);
	_stack->addChild(stackBg);
    return true;
}

