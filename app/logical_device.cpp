module app;

void App::createLogicalDevice(){
    std::optional<std::uint32_t> graphicsIndex;
    for(auto [i, qfp]: std::views::enumerate(this->physicalDevice.getQueueFamilyProperties())){
        if(((qfp.queueFlags & vk::QueueFlagBits::eGraphics) != vk::QueueFlags{}) && this->physicalDevice.getSurfaceSupportKHR(i, this->surface)){
            graphicsIndex = static_cast<std::uint32_t>(i);
            break;
        }
    }if(!graphicsIndex.has_value()){
        throw std::runtime_error("Could not find a queue supporting both graphics and present");
    }

    std::vector<float> queuePriorities = {1.0f};
    vk::DeviceQueueCreateInfo deviceQueueCI = { //vk::DeviceQueueCreateInfo is for specifying the number of queues wanted from a single queue family
        .queueFamilyIndex = graphicsIndex.value(),
        .queueCount = static_cast<std::uint32_t>(queuePriorities.size()),
        .pQueuePriorities = queuePriorities.data()
    };

    const std::vector<const char*> requiredExtensions = {vk::KHRSwapchainExtensionName}; //These are Device level extensions btw

    vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features, vk::PhysicalDeviceVulkan13Features>
        featureChain = {
            {},
            {.shaderDrawParameters = true},
            {.dynamicRendering = true},
        };

    vk::DeviceCreateInfo deviceCI{
        .pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &deviceQueueCI,
        .enabledExtensionCount = static_cast<std::uint32_t>(requiredExtensions.size()),
        .ppEnabledExtensionNames = requiredExtensions.data()
    };

    this->device = this->physicalDevice.createDevice(deviceCI);

    this->graphicsQueue = this->device.getQueue(graphicsIndex.value(), 0);
}
