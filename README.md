## Build Commands
This project uses cmake to build
can add "--parallel" to second command to speed up compilation (useful if building SDL from source)
### Desktop
by default assumes system has a dynamic SDL3 library installed
can add "-DUSE_SDL_SYSTEM=OFF" to first command to download sdl source instead of using system library
```
cmake -S . -B build
cmake --build build
```
### Web
Requires emscripten to be installed
Automatically downloads sdl source (can't use system lib)
```
emcmake cmake -S . -B build_web
cmake --build build_web
```

