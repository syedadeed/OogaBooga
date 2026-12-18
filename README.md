# OogaBooga

A from-scratch Vulkan renderer written in modern C++ (C++23 modules), built as a learning project while following the [Vulkan tutorial](https://docs.vulkan.org/tutorial/latest/).

The name says it all: this is a playground for figuring out how Vulkan actually works, one pipeline stage at a time.

## Stack

| Piece | Role |
| --- | --- |
| **Vulkan cpp module** (`vk::raii::*`) | C++ bindings for Vulkan. RAII handles mean no manual `volk` loader needed. |
| **GLFW** | Window creation and platform/input layer. |
| **VMA** (VulkanMemoryAllocator) | Simplifies device memory allocation. |
| **Vulkan Validation Layers** (VVL) | Debug and error checking. Loaded from `external/lib` via `VK_ADD_LAYER_PATH`. |
| **slangc** | Compiles Slang shaders to SPIR-V (planned, not wired up yet). |

Dependencies are vendored into `external/` (`include/` + `lib/`) so the build has no system-wide Vulkan install requirement beyond a driver.

## Layout

```
.
├── main.cpp                  # entry point
├── run.sh                    # build / run / dependency helper
├── compile_commands.json     # generated clangd / language server database
├── app/
│   ├── app.cppm              # exported `app` module: App class, GLFW guard
│   ├── instance.cpp          # instance creation, extension/layer checks, debug messenger
│   └── physical_device.cpp   # physical device enumeration and suitability checks
├── external/
│   ├── include/              # Vulkan-Headers, GLFW, VMA
│   └── lib/                  # libglfw3.a + Vulkan Validation Layers
└── notes.txt                 # working notes on Vulkan concepts
```

`external/` is gitignored; `./run.sh -i` regenerates it.

## Requirements

- `clang++` with C++23 module support (`-fmodules-driver`)
- `libc++`
- Vulkan drivers
- `git`, `curl`, `jq`, `tar`, `cmake`, `make` (only for fetching dependencies)

## Usage

`run.sh` is the single entry point:

```bash
./run.sh -i   # download & vendor dependencies (Vulkan-Headers, GLFW, VMA, VVL)
./run.sh -c   # compile only (leaves a.out in the project root)
./run.sh -r   # compile and run (default)
./run.sh -b   # regenerate compile_commands.json via bear
```

Compilation produces `a.out` in the project root. `-r` runs it with
`VK_ADD_LAYER_PATH` pointing at `external/lib` (for the vendored validation
layers) and deletes `a.out` afterwards. The build defines
`VULKAN_HPP_NO_STRUCT_CONSTRUCTORS` and targets Vulkan API 1.4.

## Status

Window, instance, and physical device selection are working:

- GLFW window creation (no client API) and an event loop
- `vk::raii::Instance` created with the WSI extensions reported by GLFW
- Required instance extensions and validation layer are verified against what
  the loader/driver actually supports before creation, with clear errors
- Debug utils messenger printing validation warnings/errors to stderr
- Physical devices are enumerated and listed; the user picks one from stdin
- The selected device is checked for Vulkan 1.4, a graphics queue, the
  swapchain extension, and the required features (`shaderDrawParameters`,
  `dynamicRendering`) before being accepted

Next up, following the tutorial: logical device → queues → swapchain →
dynamic rendering → graphics pipeline.

See `notes.txt` for concept notes and `run.sh` for the exact build flags.

Works on my machine (Arch Linux + Wayland); if you have a different stack, change things accordingly.

Use `clice` for the LSP (the current release has a bug; use the latest pre-release).
