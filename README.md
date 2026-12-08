# OogaBooga

A from-scratch Vulkan renderer written in modern C++ (C++23 modules), built as a learning project while following the [Vulkan tutorial](https://docs.vulkan.org/tutorial/latest/).

The name says it all: this is a playground for figuring out how Vulkan actually works, one pipeline stage at a time.

## Stack

| Piece | Role |
| --- | --- |
| **Vulkan cpp module** (`vk::raii::*`) | C++ bindings for Vulkan. RAII handles mean no manual `volk` loader needed. |
| **GLFW** | Window creation and platform/input layer. |
| **VMA** (VulkanMemoryAllocator) | Simplifies device memory allocation. |
| **slangc** | Compiles Slang shaders to SPIR-V. |

Dependencies are vendored into `external/` (`include/` + `lib/`) so the build has no system-wide Vulkan install requirement beyond a driver.

## Layout

```
.
├── main.cpp              # entry point
├── run.sh                # build / run / dependency helper
├── compile_commands.json # clangd / language server database
├── external/
│   ├── include/          # Vulkan-Headers, GLFW, VMA
│   └── lib/              # libglfw3.a
└── notes.txt             # working notes on Vulkan concepts
```

## Requirements

- `clang++` with C++23 module support (`-fmodules-driver`)
- `libc++`
- Vulkan drivers
- `git`, `curl`, `jq`, `cmake`, `make` (only for fetching dependencies)

## Usage

`run.sh` is the single entry point:

```bash
./run.sh -i   # download & vendor dependencies (Vulkan-Headers, GLFW, VMA)
./run.sh -c   # compile only
./run.sh -r   # compile and run (default)
./run.sh -b   # regenerate compile_commands.json via bear
```

Compilation produces `a.out` in the project root; `-r` runs and removes it afterwards.

## Status

Early days. `main.cpp` currently just imports the Vulkan module and returns. The
roadmap follows the tutorial: instance → physical/logical device → queues →
swapchain → dynamic rendering → graphics pipeline.

See `notes.txt` for concept notes and `run.sh` for the exact build flags.

Works on my machine(archlinux+wayland), if you have a different stack change stuff accordingly.

Use clice when for the lsp(the current release has a bug use the latest pre-release).
