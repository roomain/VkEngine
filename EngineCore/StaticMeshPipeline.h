#pragma once
/***********************************************
* @headerfile StaticMeshPipeline.h
* @date 06 / 09 / 2026
* @author Roomain
************************************************/
#include <vector>
#include <string>
#include <memory>
#include "Pipeline.h"
#include "Device.h"
#include "enginecore_globals.h"

class ENGINECORE_EXPORT StaticMeshPipeline : public Pipeline
{
public:
	StaticMeshPipeline() = delete;
	explicit StaticMeshPipeline(const std::string& a_name, VkDevice a_device, const std::vector<ShaderReflectPtr>& a_shaders);
	~StaticMeshPipeline()final = default;
};