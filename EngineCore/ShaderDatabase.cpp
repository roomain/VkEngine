#include "pch.h"
#include "ShaderDatabase.h"
#include "ShaderGLSLCompiler.h"
#include "ShaderSlangCompiler.h"
#include "Device.h"
#include "ShaderVulkanReflection.h"

void serialize(std::ofstream& a_file, const ShaderDescription& a_desc)
{
	a_file.write(reinterpret_cast<const char*>(&a_desc), sizeof(ShaderDescription));
}

ShaderDescription deserialize(std::ifstream& a_file)
{
	ShaderDescription desc;
	a_file.read(reinterpret_cast<char*>(&desc), sizeof(ShaderDescription));
	return desc;
}

BinaryCodec<ShaderDescription> ShaderDatabase::s_codec{
		serialize, deserialize
};


VkShaderStageFlags shaderTypeFromExtension(const std::string_view a_shaderName)
{
	VkShaderStageFlags flag = 0;
	if (a_shaderName.contains(".vert"))
		flag |= VK_SHADER_STAGE_VERTEX_BIT;
	if (a_shaderName.contains(".tesc"))
		flag |= VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
	if (a_shaderName.contains(".tese"))
		flag |= VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
	if (a_shaderName.contains(".geom"))
		flag |= VK_SHADER_STAGE_GEOMETRY_BIT;
	if (a_shaderName.contains(".frag"))
		flag |= VK_SHADER_STAGE_FRAGMENT_BIT;
	if (a_shaderName.contains(".comp"))
		flag |= VK_SHADER_STAGE_COMPUTE_BIT;
	if (a_shaderName.contains(".task"))
		flag |= VK_SHADER_STAGE_TASK_BIT_EXT;
	if (a_shaderName.contains(".mesh"))
		flag |= VK_SHADER_STAGE_MESH_BIT_EXT;

	return flag;
}

class ResourcesLogging : public IResourcesLogging
{
public:
	ResourcesLogging() = default;
	~ResourcesLogging() = default;

	void logCompileError(const std::string& a_message) override
	{
		Log::error("{}", a_message);
	}

	void range(const unsigned int a_range, const unsigned int a_current)override
	{
		float percent = static_cast<float>(a_current) / static_cast<float>(a_range) * 100;		 
		Log::info("loading {}%", percent);
	}
};


ShaderDatabase::ShaderDatabase(const std::string& a_resourceFilename, const std::shared_ptr<Device>& a_device, const std::string& a_shaderpath) :
	m_shadersDirectory{ a_shaderpath }, m_device{ a_device }
{
	m_resourceFile = std::make_unique<Resource<ShaderDescription>>(a_resourceFilename, s_ResourceVersion, ShaderDatabase::s_codec);
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".vert");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".tesc");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".tese");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".geom");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".frag");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".comp");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".task");
	m_resourceFile->addCompiler<ShaderGLSLCompiler>(".mesh");
	m_resourceFile->addCompiler<ShaderSlangCompiler>(".slang");

	ResourcesLogging resLog;
	m_resourceFile->update(resLog, m_shadersDirectory);

	// init
	m_shaderDatabase[VK_SHADER_STAGE_VERTEX_BIT];
	m_shaderDatabase[VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT];
	m_shaderDatabase[VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT];
	m_shaderDatabase[VK_SHADER_STAGE_GEOMETRY_BIT];
	m_shaderDatabase[VK_SHADER_STAGE_FRAGMENT_BIT];
	m_shaderDatabase[VK_SHADER_STAGE_COMPUTE_BIT];
	m_shaderDatabase[VK_SHADER_STAGE_ALL_GRAPHICS];
	m_shaderDatabase[VK_SHADER_STAGE_RAYGEN_BIT_KHR];
	m_shaderDatabase[VK_SHADER_STAGE_ANY_HIT_BIT_KHR];
	m_shaderDatabase[VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR];
	m_shaderDatabase[VK_SHADER_STAGE_MISS_BIT_KHR];
	m_shaderDatabase[VK_SHADER_STAGE_INTERSECTION_BIT_KHR];
	m_shaderDatabase[VK_SHADER_STAGE_CALLABLE_BIT_KHR];
	m_shaderDatabase[VK_SHADER_STAGE_TASK_BIT_EXT];
	m_shaderDatabase[VK_SHADER_STAGE_MESH_BIT_EXT];
	m_shaderDatabase[VK_SHADER_STAGE_SUBPASS_SHADING_BIT_HUAWEI];
	m_shaderDatabase[VK_SHADER_STAGE_CLUSTER_CULLING_BIT_HUAWEI];

	size_t index = 0;
	for (auto iter = m_resourceFile->cbegin(); iter != m_resourceFile->cend(); ++iter)
	{
		m_shaderDatabase[iter->shaderStage].emplace(iter->dataName.data(), ShaderEntry{index++, nullptr});
	}
}


bool ShaderDatabase::addShaders(const std::vector<std::string>& a_files)
{
	ResourcesLogging resLog;
	if (m_resourceFile->add(resLog, a_files))
	{
		size_t index = 0;
		for (auto iter = m_resourceFile->cbegin(); iter != m_resourceFile->cend(); ++iter)
		{
			if (!m_shaderDatabase[iter->shaderStage].contains(iter->dataName.data()))
				m_shaderDatabase[iter->shaderStage].emplace(iter->dataName.data(), ShaderEntry{index,nullptr});
			index++;
		}
		return true;
	}
	return false;
}



ShaderConst_iterator ShaderDatabase::cbegin(const VkShaderStageFlagBits a_stage)const
{
	return m_shaderDatabase.at(a_stage).cbegin();
}

ShaderConst_iterator ShaderDatabase::cend(const VkShaderStageFlagBits a_stage)const
{
	return m_shaderDatabase.at(a_stage).cend();
}

ShaderReflectPtr ShaderDatabase::loadshader(const VkShaderStageFlagBits a_stage, const std::string& a_name)
{
	if (!m_shaderDatabase[a_stage][a_name].shader)
	{
		m_shaderDatabase[a_stage][a_name].shader = std::make_shared<ShaderVulkanReflection>(
			m_device.lock()->deviceContext().vkDevice,
			m_resourceFile->read(m_shaderDatabase[a_stage][a_name].shaderIndex),
			m_resourceFile->description(m_shaderDatabase[a_stage][a_name].shaderIndex));
	}
	return m_shaderDatabase[a_stage][a_name].shader;
}