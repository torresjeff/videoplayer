# Dependencies
## pkg-config
```bash
brew install pkg-config
```

## FFmpeg 7
```bash
brew install ffmpeg@7
```

## SDL2
```bash
brew install sdl2
```

# Building
From the root of the CMake project:
```bash
mkdir build
cd build
cmake ..
make
```

# Running
Binaries will be placed in `build/bin`