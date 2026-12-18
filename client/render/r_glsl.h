/*
 * r_glsl.h - optional GLSL program subsystem
 * Keeps the legacy ARB/fixed-function renderer as the fallback.
 */
#ifndef R_GLSL_H
#define R_GLSL_H

bool R_GLSL_Init( void );
void R_GLSL_Shutdown( void );
bool R_GLSL_IsAvailable( void );

#endif /* R_GLSL_H */
