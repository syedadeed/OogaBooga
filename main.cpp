//https://docs.vulkan.org/tutorial/latest/03_Drawing_a_triangle/00_Setup/02_Validation_layers.html

import std;
import vulkan;

#define GLFW_INCLUDE_NONE //This is used to ensure GLFW include neither the c vulkan headers nor the OpenGL headers
#include <GLFW/glfw3.h>
//This is the only glfw function which depends on c vulkan header definitions, so instead i declared it myself rather than letting glfw pollute my file with c vulkan definitions.
extern "C" vk::Result glfwCreateWindowSurface(vk::Instance instance, GLFWwindow* window, const vk::AllocationCallbacks* allocator, vk::SurfaceKHR* surface);

std::uint32_t WIDTH  = 800;
std::uint32_t HEIGHT = 600;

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
        vk::raii::Context context;
        vk::raii::Instance instance = nullptr;

        void initWindow(){
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            window = glfwCreateWindow(WIDTH, HEIGHT, "Fuck", nullptr, nullptr);
        }

        void initVulkan(){
            createInstance();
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
                .apiVersion = vk::ApiVersion14
            };

            std::uint32_t requiredExtensionsCount = 0;
            auto requiredExtensions = glfwGetRequiredInstanceExtensions(&requiredExtensionsCount); //Just provides official instance levele vulkan WSI extension names(VK_KHR_surface and VK_KHR_wayland_surface for wayland linux)

            //Checking if the vulkan driver has implemented the extensions present in requiredExtensions
            auto supportedExtensions = context.enumerateInstanceExtensionProperties(); //returns all instance level extensions implemented by the vulkan driver

            for(auto& requiredExtension: std::span(requiredExtensions, requiredExtensionsCount)){
                auto not_found = std::ranges::none_of(
                        supportedExtensions,
                        [requiredExtension](auto& supportedExtension){
                            return std::strcmp(supportedExtension.extensionName, requiredExtension) == 0;
                        }
                    );
                if(not_found){
                    throw std::runtime_error("Required WSI instance level extension not supported: " + std::string(requiredExtension));
                }
            }

            //TODO: Add validation layers as well
            vk::InstanceCreateInfo instanceInfo{
                .pApplicationInfo = &appInfo,
                .enabledExtensionCount = requiredExtensionsCount,
                .ppEnabledExtensionNames = requiredExtensions
            };

            instance = vk::raii::Instance(context, instanceInfo);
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
