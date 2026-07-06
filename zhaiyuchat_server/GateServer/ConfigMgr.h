#pragma once

#include "const.h"

struct SectionInfo {
	SectionInfo(){}
	~SectionInfo() { _section_datas.clear(); }

	SectionInfo(const SectionInfo& src) {
		_section_datas = src._section_datas;
	}
	SectionInfo& operator = (const SectionInfo& src) {
		if (&src == this) {
			return *this;
		}
		this->_section_datas = src._section_datas;
		return *this;
	}

	std::map<std::string, std::string> _section_datas;
	// 通过key获取value，如果没有该key，返回空字符串
	std::string operator[](const std::string& key) {
		if (_section_datas.find(key) == _section_datas.end()) {
			return "";
		}

		return _section_datas[key];
	}

};

class ConfigMgr
{
public:
	~ConfigMgr() {
		_config_map.clear();
	}
	
	// 通过section获取SectionInfo，如果没有该section，返回空的SectionInfo
	SectionInfo operator[](const std::string& section) {
		if (_config_map.find(section) == _config_map.end()) {
			return SectionInfo();
		}
		return _config_map[section];
	}

	static ConfigMgr& Inst() {
		static ConfigMgr cfg_mgr;
		return cfg_mgr;
	}

	ConfigMgr(const ConfigMgr&) = delete;
	ConfigMgr operator = (const ConfigMgr&) = delete;
private:
	ConfigMgr();
	// 存储section和key-value对的map 
	std::map<std::string, SectionInfo> _config_map;
};
