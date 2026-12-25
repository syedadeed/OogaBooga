module app;

void App::pickPhysicalDevice(){
    auto physicalDevices = this->instance.enumeratePhysicalDevices();
    if(physicalDevices.empty()){
        throw std::runtime_error("No GPUs with vulkan support");
    }

    for(auto [i, pd]: std::views::enumerate(physicalDevices)){
        std::println("{}: {}", i, pd.getProperties().deviceName.data());
    }
    std::print("Which Gpu you wanna pick: ");
    std::size_t pdIdx; std::cin >> pdIdx; //TODO: Waiting for cpp29 std::scan to fix this bs

    if (isDeviceSuitable(physicalDevices.at(pdIdx)) == false){
        throw std::runtime_error("GPU is not good enough fuck off :)");
    }

    this->physicalDevice = physicalDevices.at(pdIdx);
}

bool App::isDeviceSuitable(vk::raii::PhysicalDevice& pd){
    //VkPhysicalDeviceProperties is pre 1.1 era struct, the modern replacement is VkPhysicalDeviceProperties2 which has pnext and stype fields, similar story for VkPhysicalDevicefeatures, VkQueueFamilyProperties

    bool supportsVulkan14 = pd.getProperties().apiVersion >= this->apiVersion;

    //PS: Any family supporting graphics or compute implicitly supports transfer operations
    bool supportsGraphicsAndPresent = false;
    for(auto [i, qfp]: std::views::enumerate(pd.getQueueFamilyProperties())){
        if(((qfp.queueFlags & vk::QueueFlagBits::eGraphics) != vk::QueueFlags{}) && pd.getSurfaceSupportKHR(i, this->surface)){
            supportsGraphicsAndPresent = true;
            break;
        }
    }

    const std::vector<const char*> requiredExtensions = {vk::KHRSwapchainExtensionName}; //These are Device level extensions btw

    //Checking if the vulkan icd has implemented the extensions present in requiredExtensions
    auto supportedExtensions = pd.enumerateDeviceExtensionProperties();

    bool supportsRequiredExtensions = true;
    for(auto& requiredExtension: requiredExtensions){
        auto notFound = std::ranges::none_of(
                supportedExtensions,
                [requiredExtension](auto& supportedExtension){
                    return std::strcmp(supportedExtension.extensionName, requiredExtension) == 0;
                }
            );
        if(notFound){
            supportsRequiredExtensions = false;
            break;
        }
    }

    auto features = pd.getFeatures2<vk::PhysicalDeviceFeatures2,
         vk::PhysicalDeviceVulkan11Features,
         vk::PhysicalDeviceVulkan13Features>();
    
    bool supportsRequiredFeatures = features.get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters && //Allows for exposing built-in draw metadata variables inside shaders
        features.get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering;

    return supportsVulkan14 && supportsGraphicsAndPresent && supportsRequiredExtensions && supportsRequiredFeatures;
}
