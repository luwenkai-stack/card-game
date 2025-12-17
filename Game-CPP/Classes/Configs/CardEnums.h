#pragma once
#include <cstdint>
#include <map>
/**
* @enum class: CardSuitType
* @brief: 表示卡牌花色类型
* @duty: 提供卡牌花色类型的标准化表示
* @usage: 用于卡牌对象的创建和操作
**/
enum class CardSuitType {
	CST_NONE = -1,
    	CST_CLUBS,		//梅花
    	CST_DIAMONDS,	//方块
    	CST_HEARTS,		//红桃
    	CST_SPADES,		//黑桃
    	CST_NUM_CARD_SUIT_TYPE
};
const std::map<CardSuitType, std::string> SuitName = {
    {CardSuitType::CST_CLUBS, "club.png"},
    {CardSuitType::CST_DIAMONDS, "diamond.png"},
    {CardSuitType::CST_HEARTS, "heart.png"},
    {CardSuitType::CST_SPADES, "spade.png"}
};

/**
* @enum class: CardFaceType
* @brief: 表示卡牌面值类型
* @duty: 提供卡牌面值类型的标准化表示
* @usage: 用于卡牌对象的创建和操作
**/
enum class CardFaceType {
    CFT_NONE = -1,
    CFT_ACE,	//A
    CFT_TWO,	//2
    CFT_THREE,  //3
    CFT_FOUR,   //4
    CFT_FIVE,   //5
    CFT_SIX,    //6
    CFT_SEVEN,  //7
    CFT_EIGHT,  //8
    CFT_NINE,   //9
    CFT_TEN,    //10
    CFT_JACK,   //J
    CFT_QUEEN,  //Q
    CFT_KING,   //K
    CFT_NUM_CARD_FACE_TYPE
};
const std::map<CardFaceType, std::string> FaceName = {
    {CardFaceType::CFT_ACE, "A"},
    {CardFaceType::CFT_JACK, "J"},
    {CardFaceType::CFT_QUEEN, "Q"},
    {CardFaceType::CFT_KING, "K"}
};

// 在CardEnums.h中添加
inline int getCardTag(CardSuitType suit, CardFaceType face) {
    return static_cast<int>(suit) * 10000 + static_cast<int>(face); // 与现有加载逻辑一致
}