#include "semaphore.h"

#include "../device.h"
#include "../utils.h"

namespace galaxias
{

Semaphore::Semaphore(const Device& device)
    : device_{device}
{
    static VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    ensure(device_.functions().vkCreateSemaphore(device_.logical(), &semaphoreInfo, nullptr, &semaphore_),
           "Create semaphore");
}

Semaphore::~Semaphore() { device_.functions().vkDestroySemaphore(device_.device(), semaphore_, nullptr); }

} // namespace galaxias
