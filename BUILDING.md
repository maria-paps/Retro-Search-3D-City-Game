# BUILDING RetroSearch

Instructions to build RetroSearch on Windows / Linux / macOS.

---

## Requirements

- C++17 compiler  
  - Windows: Visual Studio 2019+ or MinGW  
  - Linux: g++ 9+  
  - macOS: clang 12+  
- CMake 3.15+  
- OpenGL 3.3+ runtime  

---

## External Libraries

Libraries are located in `external/`:

| Library | Path | Notes |
|---------|------|-------|
| GLEW | `external/glew-1.13.0` | OpenGL extensions loader |
| GLFW | `external/glfw-3.2.1` | Windowing & Input |
| GLM | `external/glm-0.9.7.1` | Mathematics |
| SOIL | `external/Simple-OpenGL-Image-Library` | Texture loader |
| TinyOBJLoader | `external/tinyobjloader` | Model loader |
| TinyXML2 | `external/tinyxml2` | XML parser |

> Libraries must be in default include/lib paths for building.

---

## Build with CMake (Recommended)

1. Create a build folder:
```bash
mkdir build
cd build
```

2. Generate project files with CMake:
```bash
cmake ..
```

3. Build:
```bash
cmake --build . --config Release
```

4. Run:
```bash
./RetroSearch     # Linux/macOS
RetroSearch.exe   # Windows
```

## Build with Visual Studio (Windows)

1. Open CMakeLists.txt or create a new project:
```File → Open → CMake```
2. Select Configuration: Release or Debug
3. Build → Build Solution
3. Run RetroSearch.exe in build/Release folder


