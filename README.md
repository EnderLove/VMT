![plot](./extras/img/Banner.png)

# VMT (Violet Multithread Ray Tracer) 

VMT is an offline, CPU-based path tracer inspired by Peter Shirley's Ray Tracing book series. Rather than a fully functional engine, this project serves as an educational sandbox to explore Physically Based Rendering (PBR) and develop multithreaded solutions for computationally heavy algorithms.

My current focus is on deeply understanding rendering equations, exploring low-level algorithmic optimizations, and implementing robust CPU multithreading to make path tracing viable even on older hardware. This repository also acts as an archive for my personal notes, papers, and articles on graphics programming :D

## Features 

- **Materials:** Metal, Lambertian, Resin, Diffuse Light, Dielectric.
- **Camera:** Motion Blur, Depth of Field.
- **Acceleration:** BVH.
- **Real-time:** Live preview visualization with SDL3.

## Future Work 

Once the CPU architecture is fully optimized, the next major milestone is translating the renderer to massively parallelized hardware. This will involve utilizing compute shaders via a modern graphics API (like Vulkan or DirectX) or CUDA, with the ultimate goal of generating a highly efficient, real-time renderer.

Currently, the renderer runs entirely on CPU threads. While the project was recently ported to Windows, it is intended to support both Linux and Windows going forward.

## Gallery

## Build Instructions

### Windows

The Windows setup includes all required SDL3 headers and `.dll` files, so you do not need to install SDL3 separately.

There is also a build `.bat` script that runs `premake.exe` from the `vendor` directory, so you do not need to install Premake either.

1. Run the build `.bat` script to generate a solution compatible with Visual Studio 2022+.
2. Open the generated solution in Visual Studio 2022+ to build and run the project, or compile it directly from the project root directory using:

```bash
make -C build config=release
