#pragma once
/***********************************************
* @headerfile ShaderVulkanReflection.h
* @date 01 / 12 / 2026
* @author Roomain
************************************************/
#include <vector>
#include <optional>
#include <functional>
#include <vulkan/vulkan.hpp>
#include "spirv_reflect.h"
#include "BinaryData.h"

struct ShaderDescription;

using ReflectionLogger = std::function<void(const std::string&, const std::source_location&)>;

/*@brief Reflection of shader binary: prepare shader description*/
class ShaderVulkanReflection
{

private:
	static inline ReflectionLogger s_Logger;

	SpvReflectShaderModule m_shaderReflectModule;								/*!< spirv reflection module*/
	VkShaderModule m_shaderModule = VK_NULL_HANDLE;								/*!< shader module*/
	VkPipelineShaderStageCreateInfo m_stageCreateInfo;
	VkShaderStageFlagBits m_shaderStage;										/*!< shader type*/
	std::vector<VkVertexInputAttributeDescription> m_vertexAttribInput;			/*!< vertex input attribute*/
	std::optional<VkPipelineVertexInputStateCreateInfo> m_optVertexInput;		/*!< vertex input*/
	std::vector<VkDescriptorSetLayoutBinding> m_uniformBindings;				/*!< uniform bindings*/
	std::optional<VkPushConstantRange> m_optPushConstant;						/*!< push constant*/
	std::optional<VkPipelineColorBlendStateCreateInfo> m_optFragOutput;			/*!< fagment shader output*/

	void setupBindings();
	void setupUniformBinding();
	void setupPushConstants();
	void setupVertexInput(const SpvReflectInterfaceVariable* a_variable);

public:
	static void setupReflectionLogger(const ReflectionLogger& a_logger) { s_Logger = a_logger; }

	ShaderVulkanReflection() = delete;
	explicit ShaderVulkanReflection(VkDevice a_device, const Binary& a_data, const ShaderDescription& a_description);
	~ShaderVulkanReflection();
	[[nodiscard]] inline const VkPipelineShaderStageCreateInfo& shaderStageCreateInfo()const
	{
		return m_stageCreateInfo;
	}

	[[nodiscard]] constexpr VkShaderStageFlagBits shaderStage()const
	{
		return m_shaderStage;
	}

	[[nodiscard]] constexpr VkShaderModule shaderModule()const
	{
		return m_shaderModule;
	}
	
	[[nodiscard]] inline const std::vector<VkVertexInputAttributeDescription>& vertexAttibutes()const
	{
		return m_vertexAttribInput;
	}

	[[nodiscard]] inline const std::optional<VkPipelineVertexInputStateCreateInfo>& vertexInput()const
	{
		return m_optVertexInput;
	}
	
	[[nodiscard]] inline const std::vector<VkDescriptorSetLayoutBinding>& uniformBindings()const
	{
		return m_uniformBindings;
	}

	[[nodiscard]] inline const std::optional<VkPushConstantRange>& pushConstant()const
	{
		return m_optPushConstant;
	}

	[[nodiscard]] inline const std::optional<VkPipelineColorBlendStateCreateInfo>& fragmentOutput()const
	{
		return m_optFragOutput;
	}
};