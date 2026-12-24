/*
 * r_pbr.h - GLSL PBR renderer interface
 * Copyright (C) 2026
 *
 * This file is part of XashXT and is distributed under the GNU GPL v3 or later.
 */
#ifndef R_PBR_H
#define R_PBR_H

#include "r_opengl.h"

bool R_PBR_Init( void );
void R_PBR_Shutdown( void );
bool R_PBR_Available( void );
bool R_PBR_Enabled( void );
void R_PBR_Bind( bool useLightmap );
void R_PBR_Unbind( void );

#endif /* R_PBR_H */
