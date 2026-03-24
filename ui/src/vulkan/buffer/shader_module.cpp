#include "shader_module.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

class Device;

ShaderModule::ShaderModule(const Device& device,
                           const Array<uint32_t, 1, MemType::Host>& vertexShader,
                           const Array<uint32_t, 1, MemType::Host>& fragmentShader)
    : fn_{device.functions()}
    , device_{device.logical()}
{
    VkShaderModuleCreateInfo shaderInfo;
    memset(&shaderInfo, 0, sizeof(shaderInfo));
    shaderInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;

    {
        shaderInfo.codeSize = vertexShader.bytes();
        shaderInfo.pCode = vertexShader.data();
        ensure(fn_.vkCreateShaderModule(device.logical(), &shaderInfo, nullptr, &vertex_),
               "Create Vertex Shader Module");
    }

    {
        shaderInfo.codeSize = fragmentShader.bytes();
        shaderInfo.pCode = fragmentShader.data();
        ensure(fn_.vkCreateShaderModule(device.logical(), &shaderInfo, nullptr, &fragment_),
               "Create Fragment Shader Module");
    }

    stages_ = {{{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                 nullptr,
                 0,
                 VK_SHADER_STAGE_VERTEX_BIT,
                 vertex_,
                 "main",
                 nullptr},
                {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                 nullptr,
                 0,
                 VK_SHADER_STAGE_FRAGMENT_BIT,
                 fragment_,
                 "main",
                 nullptr}}};
}

ShaderModule::~ShaderModule()
{
    fn_.vkDestroyShaderModule(device_, vertex_, nullptr);
    fn_.vkDestroyShaderModule(device_, fragment_, nullptr);
}

} // namespace galaxias
