#pragma once
#include <vector>
#include <string>
#include "../CardEnums.h"
#include "../Models/LevelConfig.h"
#include "../../Utils/JsonUtils.h"
#include "../../Utils/json.hpp"
using namespace std;
/**
* @class LevelConfigLoader
* @brief: 从json文件中加载关卡配置
* @duty: 解析json文件，生成关卡配置，提供关卡配置的访问接口
* @usage: 加载关卡配置，获取关卡配置信息
**/
class LevelConfigLoader
{
public:
	/**
	* @function: LoadLevelConfig
	* @brief: 加载关卡配置数据
	* @param: levelID: 关卡ID
	* @return: 关卡配置数据
	**/
	static LevelConfig LoadLevelConfig(int levelID);
private:
	static CardStaticConfig parseCardStaticConfig(const json& cardJson,const Vec2& offest = Vec2::ZERO);

};

