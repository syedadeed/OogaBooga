//https://docs.vulkan.org/tutorial/latest/03_Drawing_a_triangle/00_Setup/03_Physical_devices_and_queue_families.html

import std;
import vulkan;

#define GLFW_INCLUDE_NONE //This is used to ensure GLFW include neither the c vulkan headers nor the OpenGL headers
#include <GLFW/glfw3.h>
//This is the only glfw function which depends on c vulkan header definitions, so instead i declared it myself rather than letting glfw pollute my file with c vulkan definitions.
extern "C" vk::Result glfwCreateWindowSurface(vk::Instance instance, GLFWwindow* window, const vk::AllocationCallbacks* allocator, vk::SurfaceKHR* surface);

std::uint32_t WIDTH  = 800;
std::uint32_t HEIGHT = 600;
bool debugMode = true;

class GlfwGuard{
    public:
        GlfwGuard(){
            if(!glfwInit()){
                throw std::runtime_error("failed to initialize GLFW!");
            }
        }

        ~GlfwGuard(){
            glfwTerminate();
        }
};

class HelloTriangleApplication{
    public:
        void run(){
            initWindow();
            initVulkan();
            mainLoop();
            cleanup();
        }
    private:
        GlfwGuard glfwGuard;
        GLFWwindow *window = nullptr;
        uint32_t apiVersion = vk::ApiVersion14;
        vk::raii::Context context;
        vk::raii::Instance instance = nullptr;
        vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr; //PS: you can have as many debugMessengers as you want
        vk::raii::PhysicalDevice physicalDevice = nullptr;

        void initWindow(){
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            window = glfwCreateWindow(WIDTH, HEIGHT, "Fuck", nullptr, nullptr);
        }

        void initVulkan(){
            createInstance();
            setupDebugMessenger();
            pickPhysicalDevice();
        }

        void mainLoop(){
            while(!glfwWindowShouldClose(window)){
                glfwPollEvents();
            }
        }

        void cleanup(){

        }

        void createInstance(){
            vk::ApplicationInfo appInfo{
                .pApplicationName = "Fuck",
                .applicationVersion = vk::makeApiVersion(0, 1, 0, 0),
                .pEngineName = "No Engine", //This is about specifying if you are using engines like unity/unreal so driver can perform extra optimizations accordingly
                .engineVersion = vk::makeApiVersion(0, 1, 0, 0),
                .apiVersion = apiVersion
            };

            std::uint32_t requiredWSIExtensionsCount = 0;
            auto requiredWSIExtensions = glfwGetRequiredInstanceExtensions(&requiredWSIExtensionsCount); //Just provides official instance level vulkan WSI extension names(VK_KHR_surface and VK_KHR_wayland_surface for wayland linux)

            std::vector requiredExtensions(requiredWSIExtensions, requiredWSIExtensions + requiredWSIExtensionsCount);
            if(debugMode){
                requiredExtensions.push_back(vk::EXTDebugUtilsExtensionName);
            }
            
            //Checking if the vulkan driver has implemented the extensions present in requiredExtensions
            auto supportedExtensions = context.enumerateInstanceExtensionProperties(); //returns union of all instance level extensions implemented by vulkan loader and all vulkan icds present on the system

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
            auto supportedLayers = context.enumerateInstanceLayerProperties(); //returns all instance level layers whose implementation exists on the system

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

            vk::InstanceCreateInfo instanceInfo{
                .pApplicationInfo = &appInfo,
                .enabledLayerCount = static_cast<std::uint32_t>(requiredLayers.size()),
                .ppEnabledLayerNames = requiredLayers.data(),
                .enabledExtensionCount = static_cast<std::uint32_t>(requiredExtensions.size()),
                .ppEnabledExtensionNames = requiredExtensions.data()
            };

            instance = vk::raii::Instance(context, instanceInfo);
        }

        void setupDebugMessenger(){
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
            vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerInfo{
                .messageSeverity = severityFlags,
                .messageType = messageTypeFlags,
                .pfnUserCallback = &debugCallback,
            };

            debugMessenger = instance.createDebugUtilsMessengerEXT(debugUtilsMessengerInfo);
        }

        void pickPhysicalDevice(){
            auto physicalDevices = instance.enumeratePhysicalDevices();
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

            physicalDevice = physicalDevices.at(pdIdx);
        }

        bool isDeviceSuitable(vk::raii::PhysicalDevice& pd){
            //VkPhysicalDeviceProperties is pre 1.1 era struct, the modern replacement is VkPhysicalDeviceProperties2 which has pnext and stype fields, similar story for VkPhysicalDevicefeatures, VkQueueFamilyProperties

            bool supportsVulkan14 = pd.getProperties().apiVersion >= apiVersion;

            //PS: Any family supporting graphics or compute implicitly supports transfer operations
            bool supportsGraphics = std::ranges::any_of(
                    pd.getQueueFamilyProperties(),
                    [](auto& qfp){
                        return (qfp.queueFlags & vk::QueueFlagBits::eGraphics) != vk::QueueFlags{};
                    }
                );

            const std::vector<char const*> requiredExtensions = {vk::KHRSwapchainExtensionName}; //These are Device level extensions btw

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
                 vk::PhysicalDeviceVulkan13Features,
                 vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>(); //Extended dynamic state was promoted to Vulkan 1.3 core but Khronos kept the original *EXT struct instead of adding the flag to PhysicalDeviceVulkan13Features.
            
            bool supportsRequiredFeatures = features.get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters && //Allows for exposing built-in draw metadata variables inside shaders
                features.get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
                features.get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState; //Allows for a few more fields from pipeline object to be mutable

            return supportsVulkan14 && supportsGraphics && supportsRequiredExtensions && supportsRequiredFeatures;
        }

        //The function needs to be static cuz non static member functions have an implicit first param as `this`, if the function were non static it would fuck up the callback func signature
        //The return value dictates wether the vulkan call which lead to the calling of the callback should be aborted(typically always return vk::False here)
        static vk::Bool32 debugCallback(
                vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
                vk::DebugUtilsMessageTypeFlagsEXT type,
                const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
                void* pUserData)
        {
            std::println(std::cerr, "[Vulkan {}] {}", vk::to_string(type), pCallbackData->pMessage);
            return vk::False;
        }
};

int main(){
    try{
        HelloTriangleApplication app;
        app.run();
    }catch(const std::exception& e){
        std::println(std::cerr, "{}", e.what());
        return 1;
    }

    return 0;
}
