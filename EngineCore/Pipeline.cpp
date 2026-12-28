#include "pch.h"
#include "Shader.h"
#include "Pipeline.h"

Pipeline::Pipeline(const std::string& a_name, const std::vector<ShaderReflectPtr>& a_shaders) :
	m_pipelineName{ a_name }
{
	if (!a_shaders.empty())
	{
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
	if (m_pipeline != VK_NULL_HANDLE)
		vkDestroyPipeline(m_device, m_pipeline, nullptr);
}

const std::string& Pipeline::name()const
{
	return m_pipelineName;
}