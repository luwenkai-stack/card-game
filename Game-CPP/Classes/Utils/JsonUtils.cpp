#include "JsonUtils.h"

USING_NS_CC;
json JsonUtils::LoadJsonFile(const std::string& filepath)
{
    // 检查文件路径是否为空
	if (filepath.empty()) {
		CCLOGERROR("JsonUtils::loadJsonFile: 文件路径为空");
        	return json();
	}

    //读取文件内容
	string fileContent = FileUtils::getInstance()->getStringFromFile(filepath);
    	if (fileContent.empty()) {
        CCLOGERROR("JsonUtils::loadJsonFile: 文件内容为空");
        return json();
    	}

    //解析JSON
    try {
        json jsonRoot = json::parse(fileContent);
        if(!jsonRoot.is_object()) {
            CCLOGERROR("JsonUtils::loadJsonFile: JSON解析失败");
            return json();
        }
        return jsonRoot;
    } catch (json::parse_error& e) {
        CCLOGERROR("JsonUtils::loadJsonFile: JSON解析失败: %s", e.what());
        return json();
        }
}