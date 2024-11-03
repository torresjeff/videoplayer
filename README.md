# Video Decoding

This is just a personal repo to play around with video related stuff.

## Dependencies
#### pkg-config
```bash
brew install pkg-config
```

#### FFmpeg 7
```bash
brew install ffmpeg@7
```

#### SDL2
```bash
brew install sdl2
```

## Building
From the root of the CMake project:
```bash
mkdir build
cd build
cmake ..
make
```

## Running
Binaries will be placed in `build/bin` once they're built.

A path can technically be any URI (e.g. a URL to an online video file also works).

#### Play a video file
```bash
./VideoPlayer path/to/video/file
```

#### Print information of every frame in a video
```bash
./framedata path/to/video/file
```

#### Transmux (only copies video, strips out audio)
```bash
./transmux path/to/input/video path/to/output/video
```
