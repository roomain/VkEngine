#include "pch.h"
#include "ShaderVulkanReflection.h"
#include "Pipeline.h"

Pipeline::Pipeline(const std::string& a_name, VkDevice a_device, const std::vector<ShaderReflectPtr>& a_shaders) :
	m_pipelineName{ a_name }, m_device{ a_device }
{
	if (!a_shaders.empty())
	{
		std::vector<VkVertexInputAttributeDescription> vertexAttributes;
		std::vector<VkDescriptorSetLayoutBinding> uniformBindings;
		std::vector<VkPipelineShaderStageCreateInfo> stagesPipelineInfo;
		for (const auto& shaderReflect : a_shaders)
		{
			vertexAttributes.append_range(shaderReflect->vertexAttibutes());
			uniformBindings.append_range(shaderReflect->uniformBindings());
			stagesPipelineInfo.emplace_back(shaderReflect->shaderStageCreateInfo());
		}

		VkDescriptorSetLayoutCreateInfo descriptorLayout = initDescriptorSetLayoutCreateInfo(uniformBindings);
		VkGraphicsPipelineCreateInfo pipelineInfo = createGraphicPipeline(stagesPipelineInfo);
		VK_CHECK_EXCEPT(vkCreateDescriptorSetLayout(m_device, &descriptorLayout, nullptr, &m_descriptorSetLayout));

		//m_device = a_shaders[0]->device();
		//std::vector<VkVertexInputAttributeDescription> vertexDesc;
		//std::vector<VkDescriptorSetLayoutBinding> layoutBindings;
		//for (const auto& pShader : a_shaders)
		//{
		//	//vertexDesc.emplace_back(pShader->inputDesc());
		//	//layoutBindings.emplace_back(pShader->layoutBindings());
		//	//
		//}
		//VkPipelineLayoutCreateInfo pipelineLayoutCreateInfo = createPipelineLayoutInfo(layoutBindings);
	}
}

Pipeline::~Pipeline()
{
	if (m_descriptorSetLayout != VK_NULL_HANDLE)
		vkDestroyDescriptorSetLayout(m_device, m_descriptorSetLayout, nullptr);

	if (m_pipeline != VK_NULL_HANDLE)
		vkDestroyPipeline(m_device, m_pipeline, nullptr);
}

const std::string& Pipeline::name()const
{
	return m_pipelineName;
}