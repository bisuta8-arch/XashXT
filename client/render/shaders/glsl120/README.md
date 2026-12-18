# GLSL 1.20 compatibility shader prototype

These files are an isolated desktop OpenGL compatibility-profile shader prototype.
They are intentionally not connected to the renderer yet.

## Surface shader contract
- `uBaseTexture`: base-color texture sampler (texture unit selected by the future backend).
- `uLightDirectionView`: normalized light direction in view space.
- `uAmbientColor`: ambient RGB contribution.
- `uDiffuseColor`: diffuse RGB contribution.
- `uOpacity`: material opacity multiplier.

The vertex shader uses compatibility built-ins (`gl_Vertex`, `gl_Normal`,
`gl_MultiTexCoord0`, and the fixed-function matrices). This keeps the first
prototype aligned with the current legacy vertex submission model, but it is
not suitable for a core-only context or GLES. A separate GLES 2.0 shader variant
and explicit attribute/matrix binding are required before Android integration.

## Safety and integration
- Do not compile or bind these programs until runtime capability checks and
  a complete shader-object lifecycle are implemented.
- Keep the existing ARB program and fixed-function paths unchanged.
- Shader compilation/link failures must select the legacy renderer path.
- This prototype has not yet been compiled or GPU-tested.
