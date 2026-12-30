#pragma once
/***********************************************
* @headerfile Pipeline.h
* @date 06 / 09 / 2026
* @author Roomain
************************************************/
#include <memory>
#include <string>
#include <vulkan/vulkan.hpp>
#include "enginecore_globals.h"

class ShaderDatabase;
class ShaderVulkanReflection;

using ShaderReflectPtr = std::shared_ptr<ShaderVulkanReflection>;
#pragma warning(push)
#pragma warning( disable : 4251 )

struct ShaderInfo
{
	VkShaderStageFlagBits shaderType;
	VkShaderModule shaderModule;
};

/*@brief base  class of vulkan pipeline encapsulation*/
class ENGINECORE_EXPORT Pipeline
{
protected:
	std::string m_pipelineName;
	VkDevice m_device;
	VkPipeline m_pipeline{ VK_NULL_HANDLE };
	VkPipelineLayout m_pipelineLayout{ VK_NULL_HANDLE };
	VkDescriptorSetLayout m_descriptorSetLayout{ VK_NULL_HANDLE };

public:
	Pipeline() = delete;
	explicit Pipeline(const std::string& a_name, VkDevice a_device, const std::vector<ShaderReflectPtr>& a_shaders);
	virtual ~Pipeline();
	virtual void setup(ShaderDatabase& a_database) = 0;
	constexpr VkPipeline pipeline()const { return m_pipeline; }
	[[nodiscard]] const std::string& name()const;
	virtual void setup() = 0;
};

#pragma warning(pop)