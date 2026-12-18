# OpenGL ES 2.0 (GLSL ES 1.00) surface shader prototype

This directory contains a separate shader source variant for a future GLES 2.0
backend. It is deliberately not compiled or loaded by the current renderer.

## Vertex inputs
- `aPosition`: object-space vertex position.
- `aNormal`: object-space normal.
- `aTexCoord`: base texture coordinates.

## Uniform contract
- `uModelViewProjectionMatrix`: object-to-clip transform.
- `uNormalMatrix`: object-to-view normal transform.
- `uBaseTexture`: base-color texture.
- `uLightDirectionView`: normalized light direction in view space.
- `uAmbientColor`, `uDiffuseColor`: ambient and diffuse light colors.
- `uOpacity`: material opacity multiplier.

## Integration status
- GLSL ES 1.00 source prototype only.
- Not added to Android.mk because shader files are not compiled as C++ sources.
- No GLES 2.0 shader API loader or runtime selection has been implemented.
- The current Android path loads the Xash nanogl wrapper; its actual GLES profile
  and exported shader entry points must be verified before enabling this backend.
- Keep the existing renderer as fallback until device compilation and runtime
  tests pass.
