# OpenGL and Blender animations

- **Car dolly zoom** follows a Blender-modeled car through a lit city. The OpenGL 3.3 scene loads the included Wavefront OBJ and repeats a ten-second camera move.
- **Space Animation** follows a rocket between two planets. `space_glut` uses OpenGL primitives, and `space_vorp` implements line clipping and scanline fill. Both play a 16-second flight followed by a 3.2-second zoom toward the landing planet.

## Build with CMake

Use CMake 3.18 or newer, a C++17 compiler, and the OpenGL development libraries. The car demo needs GLFW 3.3 or newer, GLEW, GLM, and the TinyObjLoader 2.x header. The space demos need GLUT or FreeGLUT and GLU.

On Windows with MSYS2, use the **UCRT64** terminal to install the compiler, Ninja, and graphics libraries.

```sh
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,glfw,glew,glm,freeglut}
```

Put `tiny_obj_loader.h` on the compiler's include path or give CMake its directory with `-DTINYOBJLOADER_INCLUDE_DIR=/path/to/include`.

Configure and build all three executables from the repository root.

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

Use `-DBUILD_CAR_DEMO=OFF` or `-DBUILD_SPACE_DEMOS=OFF` at configure time if you only have the dependencies for the other project. Add `-DCMAKE_PREFIX_PATH=/path/to/dependencies` when the libraries are installed outside CMake's search paths.

## Run

Run `./build/car_dolly_zoom`, `./build/space_glut`, or `./build/space_vorp` from the repository root. On Windows, add `.exe` and launch from the UCRT64 terminal so the runtime DLLs are on `PATH`.

The CMake-built car demo uses the bundled model in the source checkout by default. Pass an OBJ path as the only argument to load another model or to run the executable after moving the checkout.

```sh
./build/car_dolly_zoom "/path/to/another car.obj"
```

The bundled OBJ references an untracked material file. The loader may warn that it is missing. The demo supplies its own car color and lighting.

### Code::Blocks

To use the existing Windows project, open `Car dolly zoom/Animation/Animation.cbp` and configure the GCC toolchain for your UCRT64 installation. Make the TinyObjLoader header visible to the compiler and keep the UCRT64 `bin` directory on `PATH` at runtime. When launching the executable directly, run it from the `Car dolly zoom/Animation` directory for the default OBJ path or supply the model path explicitly.
