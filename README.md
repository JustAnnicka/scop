# Project Overvies
The aim of this project is to give me an introduction in WebGL and learning how to render obj files. The scop project is part of the 42 outer core curriculum.

## Technical Constraints and my choices
- The main 3 languages I can use are C, C++, or Rust.
    - I will be using C++, maybe i'll redo the project later in Rust (which is the preffere language). 

- I can choose between OpenGL, Vulkan, or Metal for my graphic API.
    - As I have some previous experience with WebGL I will opt for OpenGL for now. If i decide to redo the project in Rust I will implement Vulkan

- There has to be a one-line coommand that checks for / installs all required dependencies to run the project.
    - For this I will use Cmake to get all dependencies using git submodules.

- The only External libraries that are permitted are those for window and event management.
    - I will either use GLFW (built in C, very minimalist, little bloat, Graphic Focus: 3D context (OpenGL/Vulkan)) or CrossWindow (C++, minimalist, Graphics Focus: Raw OS surfaces (Native APIs), has OS UI Dialogs)
    - I am unsure if event managment includes weather I am allowes to use a library OpenGL loading library to load pointers to OpenGL functions in realtime or I have to do this manually 🙃. Best guess is that it means managing user inputs / UI interface libraries

- No external libraries for loading the 3d Object / loading shaders or creating matricies. Instead I will implement these myself using my chosen rendering library
    - OpenGL 4.6 has has an included compilation for shaders within its library


# NOTES
This projects target is Linux therefore I will use the OpenGL version 4.6 which includes Pre-compiled Shaders

This porject will follow practices associated with realtime rendering architecture.

Example of project layout:
```
├─ 📂 external/                    #  Dependencies added as submodules
│  ├─ 📁 crosswindow/                    # 🖼️ OS Windows
│  ├─ 📁 opengl-registry/                # 🏛️ GL Headers
├─ 📂 src/                         #  Source Files
│  ├─ 📄 Utils.h                         # ⚙️ Utilities (Load Files, Check Shaders, etc.)
│  └─ 📄 Main.cpp                        # 🏁 Main program
├─ 📂 resources/                   #  Object files and materials (examples)  
│  ├─ 📄 teapot.obj                      # 🫖 Original Standford Computer Graphics .obj
│  └─ 📄 teapot2.cpp                     # 🫖 Blender optimized obj (a little more complex)
│  └─ 📄 teapot2.mtl                     # 🟪 material file for teapot2
├─ 📄 .gitignore                   # 🫣 Ignore certain files in git repo
├─ 📄 CMakeLists.txt               # 🔨 Build Script
└─ 📃 README.md                     # 📖 Read Me!
```




# Dependencies
- Git
- CMake
- an IDE such as Visual studio or a compiler such as GCC

# Instructions
NOTE: These are currently instructions on how install a tester OpenGL seed project not my project 
1. Install OpenGL seed
```git clone https://github.com/alaingalvan/opengl-seed --recurse-submodules```
2. Build the .make file (LINUX example)
```cmake -B build```

Install OpenGL

Check if your package system has GLFW 3.4 (if not install) //42 system has 3.3.6
```
# for Ubuntu/Debian
apt-cache policy libglfw3-dev

## if the packacke is lower please download and compile GLFW from source or clone it from github 
```

Use Cmake to build the program and check for all dependencies
```
cmake -B build
```

# Resources
## General 
- [Rust vs CPP: Performance safety and use cases comparision](https://www.codeporting.com/blog/rust_vs_cpp_performance_safety_and_use_cases_compared)
- [Comparison of modern graphic APIs](https://alain.xyz/blog/comparison-of-modern-graphics-apis)
- [Game engine architecture](https://alain.xyz/blog/game-engine-architecture)
- [Real time rendering architecture](https://alain.xyz/blog/realtime-renderer-architectures)


## Tutorials
- [Setting up OpenGL and Creating a Window in C++](https://www.youtube.com/watch?v=OR4fNpBjmq8)
- [Setting up an OpenGL Project in Ubuntu [VSCode, GLFW, GLAD, CMake]](https://www.youtube.com/watch?v=LxEFn-cGdE0)

## OpenGL
- [Wiki](https://wikis.khronos.org/opengl/Main_Page)
- [Load OpenGL Functions](https://wikis.khronos.org/opengl/Load_OpenGL_Functions)
- [Core Profile (pdf)](https://registry.khronos.org/OpenGL/specs/gl/glspec46.core.pdf)
- [Raw OpenGL](https://alain.xyz/blog/raw-opengl)
- [Shading language specifications (pdf)](https://registry.khronos.org/OpenGL/specs/gl/GLSLangSpec.4.60.pdf)

## Vulkan
- [Vulkan specifications](https://registry.khronos.org/vulkan/specs/latest/html/vkspec.html#preamble)s
- [Raw Vulkan](https://alain.xyz/blog/raw-vulkan)

## GLFW
- [Documentation](https://www.glfw.org/documentation.html)