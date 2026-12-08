#!/bin/bash

compile(){
    clang++ \
        main.cpp external/include/vulkan/vulkan.cppm \
        -std=c++23 \
        -stdlib=libc++ \
        -fmodules-driver \
        -D VULKAN_HPP_NO_STRUCT_CONSTRUCTORS \
        -I external/include \
        -L external/lib \
        -l glfw3
}

run(){
    ./a.out && rm a.out
}

gen_cdb(){
    bear -- "$0" -c
}

download_deps(){
    mkdir -p external/{include,lib}
    repo_root="$PWD"

    #Vulkan headers
    git clone https://github.com/KhronosGroup/Vulkan-Headers.git
    mv Vulkan-Headers/include/* external/include
    rm -rf Vulkan-Headers

    #Glfw
    mkdir tmp && cd tmp
    curl -Ls "$(curl -s https://api.github.com/repos/glfw/glfw/releases/latest | jq -r .tarball_url)" -o glfw.tar.gz
    cd "$(head -n 1 <<< "$(tar -xzvf glfw.tar.gz)")"
    cp -r include/GLFW ../../external/include
    cmake -B build -D GLFW_BUILD_X11=0
    cd build
    make
    cp src/libglfw3.a ../../../external/lib
    cd $repo_root
    rm -rf tmp

    #VMA
    mkdir external/include/VulkanMemoryAllocator
    mkdir tmp && cd tmp
    curl -Ls "$(curl -s https://api.github.com/repos/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator/releases/latest | jq -r .tarball_url)" -o VMA.tar.gz
    cd "$(head -n 1 <<< "$(tar -xzvf VMA.tar.gz)")"
    mv include/vk_mem_alloc.h ../../external/include/VulkanMemoryAllocator
    cd $repo_root
    rm -rf tmp
}

case "${1:--r}" in
    -i) download_deps ;;
    -c) compile ;;
    -r) compile && run ;;
    -b) gen_cdb ;;
    *)  echo "Usage: $0 [-i | -c | -r | -b]" && exit 1 ;;
esac
