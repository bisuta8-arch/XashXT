/*
 * r_glsl.h - optional GLSL Studio program subsystem.
 * Keeps the legacy renderer as the fallback.
 */
#ifndef R_GLSL_H
#define R_GLSL_H

bool R_GLSL_Init( void );
void R_GLSL_Shutdown( void );
bool R_GLSL_IsAvailable( void );
bool R_GLSL_BindStudio( bool useBaseTexture, bool useVertexColor );
void R_GLSL_UnbindStudio( void );

#endif /* R_GLSL_H */
