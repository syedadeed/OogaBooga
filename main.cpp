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

        void initWindow(){
            glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
            window = glfwCreateWindow(WIDTH, HEIGHT, "Fuck", nullptr, nullptr);
        }

        void initVulkan(){

        }

        void mainLoop(){
            while(!glfwWindowShouldClose(window)){
                glfwPollEvents();
            }
        }

        void cleanup(){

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
