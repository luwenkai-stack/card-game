#pragma once
#include "cocos2d.h"
#include <string>
#include <iostream>
using namespace cocos2d;
using namespace std;
/**
 * @class AnimationUtils
 * @brief: 提供节点动画能力
 * @duty: 封装动画逻辑
 * @usage: 用于卡牌的移动和回退
 */
class AnimationUtils
{
public:
	/**
	* @function: playMoveTo
	* @brief: 移动卡牌
	* @param: node: 需要移动的节点
	* @param: pos: 移动到的位置
	* @param: time: 移动时间
	* @param: callback: 移动完成后的回调函数
	* @return: void
	*/
	static void playMoveTo(Node* node,
        					   const Vec2& pos,
				        	   float time = 0.3f,
        					   const std::function<void()>& callback = nullptr);
private:
		AnimationUtils() = delete;
		~AnimationUtils() = delete;
};

