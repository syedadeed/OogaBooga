module;

#define GLFW_INCLUDE_NONE //This is used to ensure GLFW include neither the c vulkan headers nor the OpenGL headers
#include <GLFW/glfw3.h>

export module app;

import std;
import vulkan;

//This is the only glfw function which depends on c vulkan header definitions, so instead i declared it myself rather than letting glfw pollute my file with c vulkan definitions.
extern "C" vk::Result glfwCreateWindowSurface(vk::Instance instance, GLFWwindow* window, const vk::AllocationCallbacks* allocator, vk::SurfaceKHR* surface);

std::uint32_t WIDTH  = 800;
std::uint32_t HEIGHT = 600;
bool debugMode = std::getenv("APP_DEBUG_MODE") != nullptr;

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

export class App{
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
        std::uint32_t apiVersion = vk::ApiVersion14;
        vk::raii::Context context;
        vk::raii::Instance instance = nullptr;
        vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr; //PS: you can have as many debugMessengers as you want
        vk::raii::SurfaceKHR surface = nullptr;
        vk::raii::PhysicalDevice physicalDevice = nullptr;
        vk::raii::Device device = nullptr;
        vk::raii::Queue graphicsQueue = nullptr;

        void initWindow(){
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            this->window = glfwCreateWindow(WIDTH, HEIGHT, "Fuck", nullptr, nullptr);
        }

        void initVulkan(){
            createInstance();
            setupDebugMessenger();
            createSurface();
            pickPhysicalDevice();
            createLogicalDevice();
        }

        void mainLoop(){
            while(!glfwWindowShouldClose(this->window)){
                glfwPollEvents();
            }
        }

        void cleanup(){}

        void createInstance();

        void setupDebugMessenger();

        void createSurface(){
            vk::SurfaceKHR _surface;
            //PS: the raii varients of the data types gets automatically converted to their non raii form when needed
            if(glfwCreateWindowSurface(this->instance, this->window, nullptr, &_surface) != vk::Result::eSuccess){
                throw std::runtime_error("failed to create window surface!");
            }
            this->surface = vk::raii::SurfaceKHR(this->instance, _surface);
        }

        void pickPhysicalDevice();

        void createLogicalDevice();

        bool isDeviceSuitable(vk::raii::PhysicalDevice& pd);

        //The function needs to be static cuz non static member functions have an implicit first param as `this`, if the function were non static it would fuck up the callback func signature
        //The return value dictates wether the vulkan call which lead to the calling of the callback should be aborted(typically always return vk::False here)
        static vk::Bool32 debugCallback(
                vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
                vk::DebugUtilsMessageTypeFlagsEXT type,
                const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
                void* pUserData);
};
