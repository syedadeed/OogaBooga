module;

#define GLFW_INCLUDE_NONE //This is used to ensure GLFW include neither the c vulkan headers nor the OpenGL headers
#include <GLFW/glfw3.h>

module app;

void App::createInstance(){
    vk::ApplicationInfo appInfo{
        .pApplicationName = "Fuck",
        .applicationVersion = vk::makeApiVersion(0, 1, 0, 0),
        .pEngineName = "No Engine", //This is about specifying if you are using engines like unity/unreal so driver can perform extra optimizations accordingly
        .engineVersion = vk::makeApiVersion(0, 1, 0, 0),
        .apiVersion = this->apiVersion
    };

    std::uint32_t requiredWSIExtensionsCount = 0;
    auto requiredWSIExtensions = glfwGetRequiredInstanceExtensions(&requiredWSIExtensionsCount); //Just provides official instance level vulkan WSI extension names(VK_KHR_surface and VK_KHR_wayland_surface for wayland linux)

    auto requiredExtensions = std::vector(requiredWSIExtensions, requiredWSIExtensions + requiredWSIExtensionsCount);
    if(debugMode){
        requiredExtensions.push_back(vk::EXTDebugUtilsExtensionName);
    }
    
    //Checking if the vulkan driver has implemented the extensions present in requiredExtensions
    auto supportedExtensions = this->context.enumerateInstanceExtensionProperties(); //returns union of all instance level extensions implemented by vulkan loader and all vulkan icds present on the system

    for(auto& requiredExtension: requiredExtensions){
        auto notFound = std::ranges::none_of(
                supportedExtensions,
                [requiredExtension](auto& supportedExtension){
                    return std::strcmp(supportedExtension.extensionName, requiredExtension) == 0;
                }
            );
        if(notFound){
            throw std::runtime_error("Required instance level extension not supported: " + std::string(requiredExtension));
        }
    }

    const std::vector<char const*> requiredLayers = debugMode ? std::vector<const char*>{"VK_LAYER_KHRONOS_validation"} : std::vector<const char*>{};

    //Checking if the vulkan driver has implemented the layers present in requiredLayers
    auto supportedLayers = this->context.enumerateInstanceLayerProperties(); //returns all instance level layers whose implementation exists on the system

    for(auto& requiredLayer: requiredLayers){
        auto notFound = std::ranges::none_of(
                supportedLayers,
                [requiredLayer](auto& supportedLayer){
                    return std::strcmp(supportedLayer.layerName, requiredLayer) == 0;
                }
            );
        if(notFound){
            throw std::runtime_error("Required instance level layer not supported: " + std::string(requiredLayer));
        }
    }

    vk::InstanceCreateInfo instanceCI{
        .pApplicationInfo = &appInfo,
        .enabledLayerCount = static_cast<std::uint32_t>(requiredLayers.size()),
        .ppEnabledLayerNames = requiredLayers.data(),
        .enabledExtensionCount = static_cast<std::uint32_t>(requiredExtensions.size()),
        .ppEnabledExtensionNames = requiredExtensions.data()
    };

    this->instance = this->context.createInstance(instanceCI);
}

void App::setupDebugMessenger(){
    if(!debugMode) return;

    //eInfo and eVerbose has been left out
    vk::DebugUtilsMessageSeverityFlagsEXT severityFlags(
        vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
        vk::DebugUtilsMessageSeverityFlagBitsEXT::eError);

    //No message type has been left out
    vk::DebugUtilsMessageTypeFlagsEXT messageTypeFlags(
        vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
        vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance |
        vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation);

    //PS: you can set pUserData to this so that the debugCallback func can have access to members of this class
    vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCI{
        .messageSeverity = severityFlags,
        .messageType = messageTypeFlags,
        .pfnUserCallback = &debugCallback,
    };

    this->debugMessenger = this->instance.createDebugUtilsMessengerEXT(debugUtilsMessengerCI);
}

vk::Bool32 App::debugCallback(
        vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
        vk::DebugUtilsMessageTypeFlagsEXT type,
        const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData)
{
    std::println(std::cerr, "[Vulkan {}] {}", vk::to_string(type), pCallbackData->pMessage);
    return vk::False;
}
