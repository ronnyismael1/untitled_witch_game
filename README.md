# MOONVEIL HOLLOW

3D Witch Stardew-like game<br>

## Setting up Development Environment

So this will be cross-platform targeting Linux and Windows.
I will compile on Linux and target Windows.
Setting up the project is simple with the following commands:

```bash
sudo pacman -S alsa-lib mesa libx11 libxrandr libxi libxcursor libxinerama
sudo pacman -S raylib
```

For the cross-platform tool-chain to develop Windows application on Linux:

**Install tools**

```bash
sudo pacman -S raylib mingw-w64-gcc cmake ninja
```

**Build Raylib for Windows**

```bash
cd ~/raylib

rm -rf build-win

cmake -B build-win -S . -DBUILD_SHARED_LIBS=OFF -DPLATFORM=Desktop -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++

cmake --build build-win --config Release -j
```

## DEBUGGING

`find . -type f -name "*.cpp" -exec sh -c 'echo "==== {} ===="; cat "{}"' \;`
`find . -type f \( -name "*.cpp" -o -name "*.h" \)   -exec sh -c 'echo "==== {} ===="; cat "{}"' \;`
`find . -type f \( -name "*.cpp" -o -name "*.h" \) -exec cat {} + | wc -l`
