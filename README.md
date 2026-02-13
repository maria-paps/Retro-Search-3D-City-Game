# RetroSearch

RetroSearch is a 3D adventure game with a retro pixel-art style, built using **C++ and OpenGL**. The player navigates a 3D environment, collects keys, and opens doors, while the visuals feature a limited color palette and scanline effects.

---

## Description

- **Objective:** Collect keys and unlock doors to progress through the level.  
- **Controls:**  
  - Move: `W` / `A` / `S` / `D`  
  - Return to starting point : `SPACE`
  - FoV change: `UP` / `DOWN`   
  - Camera: Free movement with the mouse  

- **Visual Style:**  
  - 8-color pixel-style 3D  
  - Scanline shader effect  
  - Retro aesthetic with shadow mapping  

---

## Technologies

- **Language:** C++17  
- **Rendering:** OpenGL 3.3+  
- **Libraries:**  
  - [GLFW 3.2.1](external/glfw-3.2.1) - Windowing & Input  
  - [GLEW 1.13.0](external/glew-1.13.0) - OpenGL Extensions  
  - [GLM 0.9.7.1](external/glm-0.9.7.1) - Math library  
  - [SOIL / Simple-OpenGL-Image-Library](external/Simple-OpenGL-Image-Library) - Texture loading  
  - [TinyOBJLoader](external/tinyobjloader) - 3D model loading  
  - [TinyXML2](external/tinyxml2) - XML parsing  

---

## Folder Structure
RetroSearch/
- common/ # Common classes (Camera, Shader, Model, Texture, Light, Skeleton, Utils)
- external/ # External libraries (GLEW, GLFW, GLM, SOIL, TinyOBJ, TinyXML2)
- docs/ # Reports / video preview
- RetroSearch/ # Game source code and shaders
  - main.cpp
  - Door.cpp/h
  - Key.cpp/h
  - Lock.cpp/h
  - Pavement.cpp/h
  - Building.cpp/h
  - Depth.vertexshader / Depth.fragmentshader
  - ShadowMapping.vertexshader / ShadowMapping.fragmentshader
  - textures/
  - objects/
- CMakeLists.txt # Main CMake
- README.md 
- BUILDING.md 

---

## Running the Game

1. Make sure the project has been built (see [BUILDING.md](BUILDING.md)).  
2. Run the executable:  
   - Windows: `RetroSearch.exe`  
   - Linux/macOS: `./RetroSearch`  
3. Use the controls to play.

---

## Notes

- All shaders are in `RetroSearch/`.  
- All textures are in `RetroSearch/textures/`.  
- Assets must keep the folder structure to run correctly.  

---

## Credits

- Retro-style pixel aesthetic: Developer  
- Libraries: GLFW, GLEW, GLM, SOIL, TinyOBJLoader, TinyXML2

