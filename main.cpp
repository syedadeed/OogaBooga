//https://docs.vulkan.org/tutorial/latest/03_Drawing_a_triangle/01_Presentation/00_Window_surface.html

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
