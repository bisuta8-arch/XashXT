# XashXT FWGS Modernization Roadmap

This project modernizes the XashXT renderer while preserving its legacy rendering path and compatibility with existing content.

## Goals
- Keep the existing fixed-function / legacy renderer available as a fallback.
- Add runtime OpenGL and OpenGL ES capability detection.
- Introduce an isolated GLSL shader subsystem with safe capability-based selection.
- Preserve Android and Windows/Linux build targets.
- Add opt-in material features: gloss/specular maps, normal maps, and height maps.
- Improve studio and environment lighting.
- Improve water shading with depth-aware effects where supported.
- Add optional post-processing (bloom and tone mapping) only on capable hardware.

## Implementation stages
1. **Foundation:** inspect platform context creation, GL entry-point loading, renderer state, and build targets; define capability tiers.
2. **Shader subsystem:** compile/link GLSL programs, validate uniforms, log failures, and fall back cleanly to the legacy path.
3. **Materials and lighting:** add opt-in gloss, normal, and height material support; integrate studio/environment lighting.
4. **Water and post-processing:** add capability-gated water effects, framebuffer-based post-processing, bloom, and tone mapping.
5. **Validation:** build and test Android plus Windows/Linux configurations; document supported GPU tiers and fallback behavior.

## Compatibility rules
- Do not make OpenGL 4.6 a universal requirement.
- Do not remove the legacy ARB/fixed-function path.
- Do not enable new material effects by default until asset compatibility and performance are verified.
- Keep renderer changes isolated and reviewable; do not modify the default branch directly.

## Initial audit targets
- `client/render/r_opengl.cpp` and `client/render/r_opengl.h`
- `client/render/r_programs.h`
- `client/render/r_cvars.h`
- `client/render/r_main.cpp`
- `client/render/r_backend.cpp`
- `client/render/r_studio.cpp`
- `client/render/r_surf.cpp`
- `client/render/r_light.cpp`
- `client/render/r_warp.cpp`
- `client/Android.mk` and `android/jni/Application.mk`

This roadmap is a planning document, not a claim that these rendering features have already been implemented or tested.
