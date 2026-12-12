# VoxelForge — Real-time Rendering & Geometry Optimization Lab

A standalone C++17 CPU rasterizer and companion Roblox Studio LOD experiment, inspired by the challenge of rendering creator-built 3D worlds on different hardware. This is an independent educational prototype, not Roblox engine code or an official Roblox product.

## Demo

![Animated camera sweep rendered by the C++ engine](media/demo.gif)

The animation above is generated from actual C++ renderer output, not a mock-up. [Measured summary](docs/summary.csv).

## Technical architecture

```mermaid
flowchart LR
    A[Procedural scene] --> B[World to camera transform]
    B --> C{Frustum sphere test}
    C -->|Visible| D[Projected-size LOD]
    C -->|Outside| E[Reject object]
    D --> F[Mesh triangles]
    F --> G[Near/far clipping]
    G --> H[Perspective projection]
    H --> I[Barycentric rasterization]
    I --> J[Reciprocal-depth buffer]
    J --> K[Framebuffer / PPM]
```

* **Math:** vector operations, dot/cross products, camera translation/yaw/pitch, perspective projection and normalized plane-distance bounds.
* **Rendering:** CPU triangle rasterization, flat directional lighting, screen-space bounding boxes, reciprocal-depth interpolation and depth testing, near/far clipping.
* **Frustum culling:** conservative bounding-sphere tests against six camera-space planes; outside objects skip mesh transformation and rasterization. A false positive costs work; a false negative would incorrectly remove visible geometry.
* **Geometry LOD:** reusable 108-triangle and 12-triangle box meshes, selected by a conservative projected-size estimate. These are intentionally flat-shaded tessellations of the same box, so the benchmark isolates geometry workload rather than testing silhouette changes on realistic meshes.
* **Benchmark:** deterministic 2,176-building scene, three render modes, 24 camera samples, rotating mode order, warm-up, median and nearest-rank p95 CPU times, triangle counts, and image-hash parity checks.
* **Validation:** CMake, CTest, 12 named tests, and a GitHub Actions matrix configured for Linux, macOS, Windows. Only Linux was executed locally; hosted CI has not yet run.

## Measured results

Release build, Linux x86-64, Intel Xeon Platinum 8573C, GCC 14.2, 640×360, 24 measured frames per mode. Counts include two ground triangles. Timing excludes disk writes, hashing, and scene construction. This is one environment and one synthetic workload; numbers are not Roblox FPS or GPU measurements.

| Mode | Median CPU frame | p95 | Mean triangles submitted |
|---|---:|---:|---:|
| Baseline | 45.36 ms | 48.58 ms | 235,010 |
| Frustum culling | 41.76 ms | 46.14 ms | 189,736 |
| Culling + LOD | 21.40 ms | 28.19 ms | 47,016 |

Compared with baseline, culling + LOD submitted **80.0% fewer triangles** and reduced median CPU render time by **52.8%** (2.12× speedup). Culling alone matched baseline pixel hashes in all 24 benchmark frames. This is an empirical check, not a proof for every scene. The LOD benchmark's meshes have identical box silhouettes; do not generalize the visual fidelity or timings to arbitrary meshes.

## Build and run

Requires CMake 3.16+ and a C++17 compiler. No third-party C++ dependencies.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/voxelbench 24 output
```

On Windows with Visual Studio generators, run `build\Release\voxelbench.exe 24 output` instead. The first argument is the number of measured frames (3–240); the second is the output directory. Outputs include PPM images, per-frame CSV and summary CSV. PPM images can be opened in compatible viewers or converted to PNG with Pillow/ImageMagick. Re-run on your own hardware and report your actual results.

## Roblox Studio companion (unverified in Studio)

The [LocalScript](roblox/CityLOD.client.lua) generates 400 buildings locally, each with four optional facade/roof details. The camera sweeps the city; press **L** or click the HUD button to switch between all details and distance-based LOD. Hysteresis uses 75/85-stud thresholds to reduce switching. The HUD measures active detail parts and Lua update CPU time, not engine frame time. The C++ application and Roblox script are independent implementations, not a native integration.

1. Open a new Baseplate in Roblox Studio.
2. Under StarterPlayer > StarterPlayerScripts insert a LocalScript; paste `roblox/CityLOD.client.lua`.
3. Click Play. Toggle baseline/LOD while watching the HUD. Use a fresh run for each repeated measurement.
4. Open the MicroProfiler, locate `VoxelForge/LODUpdate`, and compare rendering and script costs across modes on the same machine. Record a screen capture and save the results. Do not claim performance gains before measuring.

References: [Roblox performance optimization](https://create.roblox.com/docs/performance-optimization), [MicroProfiler](https://create.roblox.com/docs/performance-optimization/microprofiler), [Roblox LOD overview](https://create.roblox.com/docs/videos/manage-level-of-detail-settings-on-roblox).

## Repository layout

- `include/engine.hpp`, `src/engine.cpp`: engine primitives and rendering pipeline
- `src/main.cpp`: benchmark harness
- `tests/tests.cpp`: deterministic validation cases
- `roblox/CityLOD.client.lua`: Roblox-specific experiment
- `docs/`: benchmark measurements and test documentation
- `media/`: animated GIF generated from the renderer
- `.github/workflows/ci.yml`: cross-platform build/test configuration

## Limitations and next steps

CPU-only, serial rasterization with no GPU API, texture sampling, shadows, occlusion culling, or production-grade asset loading. Side-plane clipping is handled by conservative object rejection and framebuffer bounds, not full homogeneous triangle clipping. Flat-shaded boxes are deliberately synthetic. Improve with a spatial hierarchy, top-left raster fill convention, mesh simplification with geometric error, tile-based parallel rasterization, real imported meshes and a Vulkan/OpenGL backend. Profile each change and preserve correctness tests.

## Development notes

AI-assisted educational prototype; independent of Roblox. Studio execution and hosted CI results are not yet verified.
