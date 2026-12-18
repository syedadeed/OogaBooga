//https://docs.vulkan.org/tutorial/latest/03_Drawing_a_triangle/00_Setup/04_Logical_device_and_queues.html

import std;
import app;

int main(){
    try{
        App app;
        app.run();
    }catch(const std::exception& e){
        std::println(std::cerr, "{}", e.what());
        return 1;
    }

    return 0;
}
