![plot](./extras/img/Banner.png)

# VMT (Violet Multithread Ray Tracer) 

VMT is an offline, CPU-based path tracer inspired by Peter Shirley's Ray Tracing book series. Rather than a fully functional engine, this project serves as an educational sandbox to explore Physically Based Rendering (PBR) and develop multithreaded solutions for computationally heavy algorithms.

My current focus is on deeply understanding rendering equations, exploring low-level algorithmic optimizations, and implementing robust CPU multithreading to make path tracing viable even on older hardware. This repository also acts as an archive for my personal notes, papers, and articles on graphics programming :D

## Features 

- Materials: Metal, Lambertian, Resin, Diffuse Light, Dielectric.
- Camera: Motion Blur, Depth of Field.

## Future Work 

Once the CPU architecture is fully optimized, the next major milestone is translating the renderer to massively parallelized hardware. This will involve utilizing compute shaders via a modern graphics API (like Vulkan or DirectX) or CUDA, with the ultimate goal of generating a highly efficient, real-time renderer.

## Gallery


