#pragma once
/***********************************************
* @headerfile ShaderDatabase.h
* @date 29 / 09 / 2026
* @author Roomain
************************************************/
#include <memory>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <vulkan/vulkan.hpp>
#include "Resource.h"
#include "ShaderDataDescription.h"
#include "enginecore_globals.h"

class Device;
class ShaderVulkanReflection;


using ShaderReflectPtr = std::shared_ptr<ShaderVulkanReflection>;
struct ShaderEntry
{
	size_t shaderIndex = 0;
	ShaderReflectPtr shader;
};

using MapStageDatabase = std::unordered_map<std::string, ShaderEntry>;
using MapShaderDatabase = std::unordered_map<VkShaderStageFlagBits, MapStageDatabase>;

using ShaderConst_iterator = MapStageDatabase::const_iterator;

#pragma warning(push)
#pragma warning( disable : 4251 )
class ENGINECORE_EXPORT ShaderDatabase
{
private:
	static BinaryCodec<ShaderDescription> s_codec;
	static constexpr uint32_t s_ResourceVersion = 1;

public:
	ShaderDatabase(const std::string& a_resourceFilename, const std::shared_ptr<Device>& a_device, const std::string& a_shaderpath);
	ShaderDatabase() = delete;
	virtual ~ShaderDatabase() = default;
	bool addShaders(const std::vector<std::string>& a_files); 
	ShaderConst_iterator cbegin(const VkShaderStageFlagBits a_stage)const;
	ShaderConst_iterator cend(const VkShaderStageFlagBits a_stage)const;
	ShaderReflectPtr loadshader(const VkShaderStageFlagBits a_stage, const std::string& a_name);

private:
	std::string m_shadersDirectory;									/*<! shader directory*/
	std::weak_ptr<Device> m_device;									/*!< device*/
	std::unique_ptr<Resource<ShaderDescription>> m_resourceFile;	/*!< shader resource file*/
	MapShaderDatabase m_shaderDatabase;								/*!< shader database with reflection*/
};
#pragma warning(pop)