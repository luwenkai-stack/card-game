#pragma once
#include "cocos2d.h"
#include <string>
#include <iostream>
#include "json.hpp"
using json = nlohmann::json;

using namespace cocos2d;
using namespace std;
/**
 * @class JsonUtils
 * @function: 加载资源文件
 * @duty: 加载资源文件
 * @usage: 加载关卡配置、卡牌资源配置、ui资源配置
 */
class JsonUtils
{
public:
	static json LoadJsonFile(const string& filepath);
private:
	JsonUtils() = delete;
	~JsonUtils() = delete;
};

