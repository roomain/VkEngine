#include "pch.h"
#include "StaticMeshPipeline.h"

StaticMeshPipeline::StaticMeshPipeline(const std::string& a_name, VkDevice a_device,  const std::vector<ShaderReflectPtr>& a_shaders) : Pipeline(a_name, a_device, a_shaders)
{
	//std::vector<VkPipelineShaderStageCreateInfo> stagesInfos;
	//for (const auto& [shaderType, shaderModule] : a_shaders)
	//	stagesInfos.emplace_back(initShaderStageCreateInfo(shaderType, shaderModule));
	//			
	//auto pipelineCreateInfo = createGraphicPipeline(stagesInfos);
	//VK_CHECK_EXCEPT(vkCreateGraphicsPipelines(m_device, VK_NULL_HANDLE, 1, &pipelineCreateInfo, nullptr, &m_pipeline))
}
