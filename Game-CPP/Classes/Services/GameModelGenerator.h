#pragma once
#include "../Configs/Models/LevelConfig.h"
#include "../Models/GmaeModel.h"

/**
* @class GameModelGenerator
* @brief: 游戏数据模型生成器类，负责从关卡配置生成游戏核心数据模型
* @duty: 解析关卡配置文件中的卡牌布局、数量等信息，构建GameModel实例，初始化主牌区/手牌区卡牌数据
* @usage: 调用静态方法Generate并传入关卡配置，获取初始化完成的游戏数据模型
**/
class GameModelGenerator {
public:
    /**
    * @function: Generate
    * @brief: 静态方法，从关卡配置生成游戏数据模型
    * @param: config: 关卡配置对象（包含当前关卡的卡牌布局、数量、位置等预设信息）
    * @return: GameModel - 初始化完成的游戏核心数据模型，包含当前关卡ID、主牌区/手牌区卡牌集合
    **/
    static GameModel Generate(const LevelConfig& config);
};