#include "pch.h"
#include <filesystem>
#include <algorithm>
#include "ShaderDatabase.h"
#include "Shader.h"
#include "ShaderResourceCompiler.h"
#include "ShaderGLSLCompiler.h"
#include "ShaderSlangCompiler.h"
#include "Device.h"
#include "enumerate.h"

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

const std::vector<std::string> g_shaderExt = {
				".slang",
				".vert",
				".tesc",
				".tese",
				".geom",
				".frag",
				".comp",
				".task",
				".mesh"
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
	m_resourceFile->update(resLog, m_shadersDirectory, g_shaderExt);

	// todo
}

ShaderDatabase::~ShaderDatabase()
{
	//
}

bool ShaderDatabase::addShaders(const std::vector<std::string>& a_files)
{
	bool bOk = true;
	for (const auto& filePath : a_files)
	{
		if (!(bOk &= addShader(filePath)))
			break;
	}
	return bOk;
}

bool ShaderDatabase::addShader(const std::string& a_file)
{
	//if (auto pDevice = m_device.lock())
	//{
	//	auto expectedBin = m_compiler->compile(a_file);
	//	if (expectedBin.has_value())
	//	{
	//		auto file = std::filesystem::path(a_file).filename().string();
	//		m_database.try_emplace(file, std::make_shared<Shader>(file, pDevice->deviceContext().vkDevice, shaderTypeFromExtension(file), expectedBin.value()));
	//		// to test no overwrite
	//		return std::filesystem::copy_file(std::filesystem::path(a_file), std::filesystem::path(m_shadersDirectory));
	//	}
	//}
	return false;
}