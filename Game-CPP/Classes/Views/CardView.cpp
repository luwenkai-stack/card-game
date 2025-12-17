#include "CardView.h"
CardView* CardView::create(CardFaceType face, CardSuitType suit)
{
	auto view = new CardView();
	if (view && view->init(face, suit))
	{
        	view->autorelease();
        return view;
	}
    	delete view;
    return nullptr;
}

bool CardView::init(CardFaceType face, CardSuitType suit)
{
	if (!Sprite::initWithFile("res/card_general.png"))
	{
		printf("CardView::init: 卡牌背景加载失败\n");
		return false;
	}
	Size cardSize = this->getTexture()->getContentSize(); // 获取背景图原始尺寸
	this->setContentSize(cardSize); // 碰撞盒尺寸 = 图片尺寸
	this->setAnchorPoint(Vec2(0.5f, 0.5f)); // 锚点居中（点击中心即可触发）
	this->setScale(1.0f); // 强制缩放为1（避免缩放导致碰撞盒错位）

	printf("CardView::init: 卡牌背景加载成功\n");
	// 打印尺寸日志（验证是否匹配图片）
	printf("卡牌尺寸：宽=%.0f，高=%.0f\n", cardSize.width, cardSize.height);


	printf("suit = %d\n", suit);
    printf("face = %d\n", face);
	std::string suitImg = getCardSuitImgName(suit);
    printf("suitImg = %s\n", suitImg.c_str());
	auto suitSprite = Sprite::create(suitImg);
	if (suitSprite) {
		suitSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
		Vec2 suitpos = Vec2(this->getContentSize().width - 45, this->getContentSize().height - 45);
        suitSprite->setPosition(suitpos);
        addChild(suitSprite,1);
		printf("CardView::init: 卡牌花色加载成功\n");
	}
	else {
        printf("CardView::init: 卡牌花色加载失败\n");
    }

	std::string faceImg = getsmallCardFaceName(face, suit);
    	auto faceSprite = Sprite::create(faceImg);
	if (faceSprite) {
		faceSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
		Vec2 facepos = Vec2(45, this->getContentSize().height - 45);
        faceSprite->setPosition(facepos);
        addChild(faceSprite,1);
        printf("CardView::init: 卡牌小数字加载成功\n");
    }
    else {
		printf("CardView::init: 卡牌小数字加载失败\n");
    }

	std::string bigfaceImg = getbigCardFaceName(face, suit);
    auto bigfaceSprite = Sprite::create(bigfaceImg);
    	if (bigfaceSprite) {
            bigfaceSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
			Vec2 centerpos = Vec2(this->getContentSize().width / 2, this->getContentSize().height / 2);
            bigfaceSprite->setPosition(centerpos);
			addChild(bigfaceSprite, 1);
            printf("CardView::init: 卡牌大数字加载成功\n");
        }
		else {
			printf("CardView::init: 卡牌大数字加载失败\n");
		}
        // 替换原有触摸监听代码
        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);
        // 关键：只监听当前卡牌节点的触摸（SceneGraphPriority），而非全局
        listener->onTouchBegan = [this](Touch* touch, Event* event) {
            // 1. 先过滤：如果卡牌不可见/已移除，直接返回false
            if (!this->isVisible() || this->getParent() == nullptr) {
                return false;
            }

            // 2. 精准检测：只响应当前卡牌的矩形区域
            Rect cardWorldRect = this->getBoundingBox(); // 卡牌的实际可视区域
            Vec2 touchWorldPos = touch->getLocation();   // 触摸点的屏幕坐标

            // 打印日志（调试用，修复后可删除）
            printf("卡牌区域：x=%.0f,y=%.0f,宽=%.0f,高=%.0f | 触摸点：(%.0f,%.0f)\n",
                cardWorldRect.origin.x, cardWorldRect.origin.y,
                cardWorldRect.size.width, cardWorldRect.size.height,
                touchWorldPos.x, touchWorldPos.y);

            // 核心：只有触摸点在卡牌矩形内，才触发回调
            if (cardWorldRect.containsPoint(touchWorldPos)) {
                if (_onClickCallback) {
                    _onClickCallback();
                }
                return true; // 只吞噬卡牌内的触摸，外部不影响
            }
            return false; // 触摸在卡牌外，不处理，交给其他节点
            };
        // 绑定到当前卡牌节点（SceneGraphPriority：节点销毁时监听器自动移除）
        _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void CardView::setOnClickCallback(const std::function<void()>& callback)
{
    	_onClickCallback = callback;
}

std::string CardView::getsmallCardFaceName(CardFaceType face, CardSuitType suit)
{
	std::string color = (suit == CardSuitType::CST_HEARTS || suit == CardSuitType::CST_DIAMONDS) ? "red" : "black";
	int faceNum = (int)face + 1;
	auto it = FaceName.find(face);
    if (it != FaceName.end()) 
        return StringUtils::format("res/number/small_%s_%s.png", color.c_str(), it->second.c_str());
	return StringUtils::format("res/number/small_%s_%d.png", color.c_str(), faceNum);
}

std::string CardView::getbigCardFaceName(CardFaceType face, CardSuitType suit)
{
	std::string color = (suit == CardSuitType::CST_HEARTS || suit == CardSuitType::CST_DIAMONDS) ? "red" : "black";
	int faceNum = (int)face + 1;
    auto it = FaceName.find(face);
    if (it != FaceName.end())
        return StringUtils::format("res/number/big_%s_%s.png", color.c_str(), it->second.c_str());
	return StringUtils::format("res/number/big_%s_%d.png", color.c_str(), faceNum);
}

std::string CardView::getCardSuitImgName(CardSuitType suit)
{
	auto it = SuitName.find(suit);
    	if (it != SuitName.end()) {
        	return "res/suits/" + it->second;
    	}
    	return "";
}
