#pragma once
#include "cocos2d.h"
#include "../Configs/CardEnums.h"
USING_NS_CC;

/**
* @class CardView
* @brief: 卡牌视图类，继承自Cocos2d-x Sprite，负责卡牌的视觉渲染与交互响应
* @duty: 加载卡牌纹理（花色、面值）、处理卡牌点击事件、管理触摸监听器状态，实现卡牌视觉表现与交互逻辑
* @usage: 通过create静态方法创建卡牌视图实例，设置点击回调处理交互，自动渲染卡牌外观
**/
class CardView : public Sprite
{
public:
    /**
    * @function: create
    * @brief: 静态创建方法，构建并初始化卡牌视图实例
    * @param: face: 卡牌面值（如A、2、K等）；suit: 卡牌花色（如梅花、方块、红桃、黑桃）
    * @return: CardView* - 初始化完成的卡牌视图指针，创建失败返回nullptr
    **/
    static CardView* create(CardFaceType face, CardSuitType suit);

    /**
    * @function: setOnClickCallback
    * @brief: 设置卡牌点击事件的回调函数
    * @param: callback: 点击回调函数对象，卡牌被点击时触发该回调
    * @return: void
    **/
    void setOnClickCallback(const std::function<void()>& callback);

protected:
    /**
    * @function: init
    * @brief: 卡牌视图初始化方法，加载卡牌纹理、初始化触摸监听器
    * @param: face: 卡牌面值；suit: 卡牌花色
    * @return: bool - 初始化成功返回true，失败返回false
    **/
    bool init(CardFaceType face, CardSuitType suit);

private:
    /**
    * @var: _onClickCallback
    * @brief: 卡牌点击回调函数对象，存储外部设置的点击事件处理逻辑
    **/
    std::function<void()> _onClickCallback;

    /**
    * @var: _listenerAdded
    * @brief: 触摸监听器添加状态标识，true表示已添加监听器，false表示未添加，默认值为false（防止重复添加监听器）
    **/
    bool _listenerAdded = false;

    /**
    * @function: getsmallCardFaceName
    * @brief: 获取卡牌小面值图片的文件名（路径）
    * @param: face: 卡牌面值；suit: 卡牌花色
    * @return: std::string - 小面值图片的完整文件名/路径
    **/
    std::string getsmallCardFaceName(CardFaceType face, CardSuitType suit);

    /**
    * @function: getbigCardFaceName
    * @brief: 获取卡牌大面值图片的文件名（路径）
    * @param: face: 卡牌面值；suit: 卡牌花色
    * @return: std::string - 大面值图片的完整文件名/路径
    **/
    std::string getbigCardFaceName(CardFaceType face, CardSuitType suit);

    /**
    * @function: getCardSuitImgName
    * @brief: 获取卡牌花色图片的文件名（路径）
    * @param: suit: 卡牌花色
    * @return: std::string - 花色图片的完整文件名/路径
    **/
    std::string getCardSuitImgName(CardSuitType suit);
};