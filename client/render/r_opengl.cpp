/*
r_opengl.cpp - OpenGL dynamically linkage
Copyright (C) 2010 Uncle Mike

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#define EXTERN

#include "hud.h"
#include "utils.h"
#include "r_local.h"
#include "r_programs.h"
#include "r_particle.h"
#include "r_weather.h"
#include "mathlib.h"
#include <stdio.h>

//#define EXTERNAL_SPOTLIGHT_TEXTURE	// use external spotlight texture instead of auto-generated texture

static dllfunc_t opengl_110funcs[] =
{
{ "glClearColor"         , (void **)&pglClearColor },
{ "glClear"              , (void **)&pglClear },
{ "glAlphaFunc"          , (void **)&pglAlphaFunc },
{ "glBlendFunc"          , (void **)&pglBlendFunc },
{ "glCullFace"           , (void **)&pglCullFace },
{ "glDrawBuffer"         , (void **)&pglDrawBuffer },
{ "glReadBuffer"         , (void **)&pglReadBuffer },
{ "glEnable"             , (void **)&pglEnable },
{ "glDisable"            , (void **)&pglDisable },
{ "glEnableClientState"  , (void **)&pglEnableClientState },
{ "glDisableClientState" , (void **)&pglDisableClientState },
{ "glGetBooleanv"        , (void **)&pglGetBooleanv },
{ "glGetDoublev"         , (void **)&pglGetDoublev },
{ "glGetFloatv"          , (void **)&pglGetFloatv },
{ "glGetIntegerv"        , (void **)&pglGetIntegerv },
{ "glGetError"           , (void **)&pglGetError },
{ "glGetString"          , (void **)&pglGetString },
{ "glFinish"             , (void **)&pglFinish },
{ "glFlush"              , (void **)&pglFlush },
{ "glClearDepth"         , (void **)&pglClearDepth },
{ "glDepthFunc"          , (void **)&pglDepthFunc },
{ "glDepthMask"          , (void **)&pglDepthMask },
{ "glDepthRange"         , (void **)&pglDepthRange },
{ "glFrontFace"          , (void **)&pglFrontFace },
{ "glDrawElements"       , (void **)&pglDrawElements },
{ "glColorMask"          , (void **)&pglColorMask },
{ "glIndexPointer"       , (void **)&pglIndexPointer },
{ "glVertexPointer"      , (void **)&pglVertexPointer },
{ "glNormalPointer"      , (void **)&pglNormalPointer },
{ "glColorPointer"       , (void **)&pglColorPointer },
{ "glTexCoordPointer"    , (void **)&pglTexCoordPointer },
{ "glArrayElement"       , (void **)&pglArrayElement },
{ "glColor3f"            , (void **)&pglColor3f },
{ "glColor3fv"           , (void **)&pglColor3fv },
{ "glColor4f"            , (void **)&pglColor4f },
{ "glColor4fv"           , (void **)&pglColor4fv },
{ "glColor3ub"           , (void **)&pglColor3ub },
{ "glColor4ub"           , (void **)&pglColor4ub },
{ "glColor4ubv"          , (void **)&pglColor4ubv },
{ "glTexCoord1f"         , (void **)&pglTexCoord1f },
{ "glTexCoord2f"         , (void **)&pglTexCoord2f },
{ "glTexCoord3f"         , (void **)&pglTexCoord3f },
{ "glTexCoord4f"         , (void **)&pglTexCoord4f },
{ "glTexCoord1fv"        , (void **)&pglTexCoord1fv },
{ "glTexCoord2fv"        , (void **)&pglTexCoord2fv },
{ "glTexCoord3fv"        , (void **)&pglTexCoord3fv },
{ "glTexCoord4fv"        , (void **)&pglTexCoord4fv },
{ "glTexGenf"            , (void **)&pglTexGenf },
{ "glTexGenfv"           , (void **)&pglTexGenfv },
{ "glTexGeni"            , (void **)&pglTexGeni },
{ "glVertex2f"           , (void **)&pglVertex2f },
{ "glVertex3f"           , (void **)&pglVertex3f },
{ "glVertex3fv"          , (void **)&pglVertex3fv },
{ "glNormal3f"           , (void **)&pglNormal3f },
{ "glNormal3fv"          , (void **)&pglNormal3fv },
{ "glBegin"              , (void **)&pglBegin },
{ "glEnd"                , (void **)&pglEnd },
{ "glLineWidth"          , (void**)&pglLineWidth },
{ "glPointSize"          , (void**)&pglPointSize },
{ "glMatrixMode"         , (void **)&pglMatrixMode },
{ "glOrtho"              , (void **)&pglOrtho },
{ "glRasterPos2f"        , (void **) &pglRasterPos2f },
{ "glFrustum"            , (void **)&pglFrustum },
{ "glViewport"           , (void **)&pglViewport },
{ "glPushMatrix"         , (void **)&pglPushMatrix },
{ "glPopMatrix"          , (void **)&pglPopMatrix },
{ "glPushAttrib"         , (void **)&pglPushAttrib },
{ "glPopAttrib"          , (void **)&pglPopAttrib },
{ "glLoadIdentity"       , (void **)&pglLoadIdentity },
{ "glLoadMatrixd"        , (void **)&pglLoadMatrixd },
{ "glLoadMatrixf"        , (void **)&pglLoadMatrixf },
{ "glMultMatrixd"        , (void **)&pglMultMatrixd },
{ "glMultMatrixf"        , (void **)&pglMultMatrixf },
{ "glRotated"            , (void **)&pglRotated },
{ "glRotatef"            , (void **)&pglRotatef },
{ "glScaled"             , (void **)&pglScaled },
{ "glScalef"             , (void **)&pglScalef },
{ "glTranslated"         , (void **)&pglTranslated },
{ "glTranslatef"         , (void **)&pglTranslatef },
{ "glReadPixels"         , (void **)&pglReadPixels },
{ "glDrawPixels"         , (void **)&pglDrawPixels },
{ "glStencilFunc"        , (void **)&pglStencilFunc },
{ "glStencilMask"        , (void **)&pglStencilMask },
{ "glStencilOp"          , (void **)&pglStencilOp },
{ "glClearStencil"       , (void **)&pglClearStencil },
{ "glIsEnabled"          , (void **)&pglIsEnabled },
{ "glIsList"             , (void **)&pglIsList },
{ "glIsTexture"          , (void **)&pglIsTexture },
{ "glTexEnvf"            , (void **)&pglTexEnvf },
{ "glTexEnvfv"           , (void **)&pglTexEnvfv },
{ "glTexEnvi"            , (void **)&pglTexEnvi },
{ "glTexParameterf"      , (void **)&pglTexParameterf },
{ "glTexParameterfv"     , (void **)&pglTexParameterfv },
{ "glTexParameteri"      , (void **)&pglTexParameteri },
{ "glHint"               , (void **)&pglHint },
{ "glPixelStoref"        , (void **)&pglPixelStoref },
{ "glPixelStorei"        , (void **)&pglPixelStorei },
{ "glGenTextures"        , (void **)&pglGenTextures },
{ "glDeleteTextures"     , (void **)&pglDeleteTextures },
{ "glBindTexture"        , (void **)&pglBindTexture },
{ "glTexImage1D"         , (void **)&pglTexImage1D },
{ "glTexImage2D"         , (void **)&pglTexImage2D },
{ "glTexSubImage1D"      , (void **)&pglTexSubImage1D },
{ "glTexSubImage2D"      , (void **)&pglTexSubImage2D },
{ "glCopyTexImage1D"     , (void **)&pglCopyTexImage1D },
{ "glCopyTexImage2D"     , (void **)&pglCopyTexImage2D },
{ "glCopyTexSubImage1D"  , (void **)&pglCopyTexSubImage1D },
{ "glCopyTexSubImage2D"  , (void **)&pglCopyTexSubImage2D },
{ "glScissor"            , (void **)&pglScissor },
{ "glGetTexEnviv"        , (void **)&pglGetTexEnviv },
{ "glPolygonOffset"      , (void **)&pglPolygonOffset },
{ "glPolygonMode"        , (void **)&pglPolygonMode },
{ "glPolygonStipple"     , (void **)&pglPolygonStipple },
{ "glClipPlane"          , (void **)&pglClipPlane },
{ "glGetClipPlane"       , (void **)&pglGetClipPlane },
{ "glShadeModel"         , (void **)&pglShadeModel },
{ "glFogfv"              , (void **)&pglFogfv },
{ "glFogf"               , (void **)&pglFogf },
{ "glFogi"               , (void **)&pglFogi },
{ NULL, NULL }
};

static dllfunc_t pointparametersfunc[] =
{
{ "glPointParameterfEXT"  , (void **)&pglPointParameterfEXT },
{ "glPointParameterfvEXT" , (void **)&pglPointParameterfvEXT },
{ NULL, NULL }
};

static dllfunc_t drawrangeelementsfuncs[] =
{
{ "glDrawRangeElements" , (void **)&pglDrawRangeElements },
{ NULL, NULL }
};

static dllfunc_t drawrangeelementsextfuncs[] =
{
{ "glDrawRangeElementsEXT" , (void **)&pglDrawRangeElementsEXT },
{ NULL, NULL }
};

static dllfunc_t sgis_multitexturefuncs[] =
{
{ "glSelectTextureSGIS" , (void **)&pglSelectTextureSGIS },
{ "glMTexCoord2fSGIS"   , (void **)&pglMTexCoord2fSGIS },
{ NULL, NULL }
};

static dllfunc_t multitexturefuncs[] =
{
{ "glMultiTexCoord1fARB"     , (void **)&pglMultiTexCoord1f },
{ "glMultiTexCoord2fARB"     , (void **)&pglMultiTexCoord2f },
{ "glMultiTexCoord3fARB"     , (void **)&pglMultiTexCoord3f },
{ "glMultiTexCoord4fARB"     , (void **)&pglMultiTexCoord4f },
{ "glActiveTextureARB"       , (void **)&pglActiveTextureARB },
{ "glClientActiveTextureARB" , (void **)&pglClientActiveTexture },
{ "glClientActiveTextureARB" , (void **)&pglClientActiveTextureARB },
{ NULL, NULL }
};

static dllfunc_t compiledvertexarrayfuncs[] =
{
//{ "glLockArraysEXT"   , (void **)&pglLockArraysEXT },
//{ "glUnlockArraysEXT" , (void **)&pglUnlockArraysEXT },
{ "glDrawArrays"      , (void **)&pglDrawArrays },
{ NULL, NULL }
};

static dllfunc_t texture3dextfuncs[] =
{
{ "glTexImage3DEXT"        , (void **)&pglTexImage3D },
{ "glTexSubImage3DEXT"     , (void **)&pglTexSubImage3D },
{ "glCopyTexSubImage3DEXT" , (void **)&pglCopyTexSubImage3D },
{ NULL, NULL }
};

static dllfunc_t atiseparatestencilfuncs[] =
{
{ "glStencilOpSeparateATI"   , (void **)&pglStencilOpSeparate },
{ "glStencilFuncSeparateATI" , (void **)&pglStencilFuncSeparate },
{ NULL, NULL }
};

static dllfunc_t gl2separatestencilfuncs[] =
{
{ "glStencilOpSeparate"   , (void **)&pglStencilOpSeparate },
{ "glStencilFuncSeparate" , (void **)&pglStencilFuncSeparate },
{ NULL, NULL }
};

static dllfunc_t stenciltwosidefuncs[] =
{
{ "glActiveStencilFaceEXT" , (void **)&pglActiveStencilFaceEXT },
{ NULL, NULL }
};

static dllfunc_t blendequationfuncs[] =
{
{ "glBlendEquationEXT" , (void **)&pglBlendEquationEXT },
{ NULL, NULL }
};

static dllfunc_t shaderobjectsfuncs[] =
{
{ "glDeleteObjectARB"             , (void **)&pglDeleteObjectARB },
{ "glGetHandleARB"                , (void **)&pglGetHandleARB },
{ "glDetachObjectARB"             , (void **)&pglDetachObjectARB },
{ "glCreateShaderObjectARB"       , (void **)&pglCreateShaderObjectARB },
{ "glShaderSourceARB"             , (void **)&pglShaderSourceARB },
{ "glCompileShaderARB"            , (void **)&pglCompileShaderARB },
{ "glCreateProgramObjectARB"      , (void **)&pglCreateProgramObjectARB },
{ "glAttachObjectARB"             , (void **)&pglAttachObjectARB },
{ "glLinkProgramARB"              , (void **)&pglLinkProgramARB },
{ "glUseProgramObjectARB"         , (void **)&pglUseProgramObjectARB },
{ "glValidateProgramARB"          , (void **)&pglValidateProgramARB },
{ "glUniform1fARB"                , (void **)&pglUniform1fARB },
{ "glUniform2fARB"                , (void **)&pglUniform2fARB },
{ "glUniform3fARB"                , (void **)&pglUniform3fARB },
{ "glUniform4fARB"                , (void **)&pglUniform4fARB },
{ "glUniform1iARB"                , (void **)&pglUniform1iARB },
{ "glUniform2iARB"                , (void **)&pglUniform2iARB },
{ "glUniform3iARB"                , (void **)&pglUniform3iARB },
{ "glUniform4iARB"                , (void **)&pglUniform4iARB },
{ "glUniform1fvARB"               , (void **)&pglUniform1fvARB },
{ "glUniform2fvARB"               , (void **)&pglUniform2fvARB },
{ "glUniform3fvARB"               , (void **)&pglUniform3fvARB },
{ "glUniform4fvARB"               , (void **)&pglUniform4fvARB },
{ "glUniform1ivARB"               , (void **)&pglUniform1ivARB },
{ "glUniform2ivARB"               , (void **)&pglUniform2ivARB },
{ "glUniform3ivARB"               , (void **)&pglUniform3ivARB },
{ "glUniform4ivARB"               , (void **)&pglUniform4ivARB },
{ "glUniformMatrix2fvARB"         , (void **)&pglUniformMatrix2fvARB },
{ "glUniformMatrix3fvARB"         , (void **)&pglUniformMatrix3fvARB },
{ "glUniformMatrix4fvARB"         , (void **)&pglUniformMatrix4fvARB },
{ "glGetObjectParameterfvARB"     , (void **)&pglGetObjectParameterfvARB },
{ "glGetObjectParameterivARB"     , (void **)&pglGetObjectParameterivARB },
{ "glGetInfoLogARB"               , (void **)&pglGetInfoLogARB },
{ "glGetAttachedObjectsARB"       , (void **)&pglGetAttachedObjectsARB },
{ "glGetUniformLocationARB"       , (void **)&pglGetUniformLocationARB },
{ "glGetActiveUniformARB"         , (void **) &pglGetActiveUniformARB },
{ "glGetUniformfvARB"             , (void **)&pglGetUniformfvARB },
{ "glGetUniformivARB"             , (void **)&pglGetUniformivARB },
{ "glGetShaderSourceARB"          , (void **)&pglGetShaderSourceARB },
{ "glVertexAttribPointerARB"      , (void **)&pglVertexAttribPointerARB },
{ "glEnableVertexAttribArrayARB"  , (void **)&pglEnableVertexAttribArrayARB },
{ "glDisableVertexAttribArrayARB" , (void **)&pglDisableVertexAttribArrayARB },
{ "glBindAttribLocationARB"       , (void **)&pglBindAttribLocationARB },
{ "glGetActiveAttribARB"          , (void **)&pglGetActiveAttribARB },
{ "glGetAttribLocationARB"        , (void **)&pglGetAttribLocationARB },
{ NULL, NULL }
};

static dllfunc_t vertexshaderfuncs[] =
{
{ "glVertexAttribPointerARB"      , (void **)&pglVertexAttribPointerARB },
{ "glEnableVertexAttribArrayARB"  , (void **)&pglEnableVertexAttribArrayARB },
{ "glDisableVertexAttribArrayARB" , (void **)&pglDisableVertexAttribArrayARB },
{ "glBindAttribLocationARB"       , (void **)&pglBindAttribLocationARB },
{ "glGetActiveAttribARB"          , (void **)&pglGetActiveAttribARB },
{ "glGetAttribLocationARB"        , (void **)&pglGetAttribLocationARB },
{ NULL, NULL }
};

static dllfunc_t cgprogramfuncs[] =
{
{ "glBindProgramARB"              , (void **)&pglBindProgramARB },
{ "glDeleteProgramsARB"           , (void **)&pglDeleteProgramsARB },
{ "glGenProgramsARB"              , (void **)&pglGenProgramsARB },
{ "glProgramStringARB"            , (void **)&pglProgramStringARB },
{ "glGetProgramivARB"             , (void **)&pglGetProgramivARB },
{ "glProgramEnvParameter4fARB"    , (void **)&pglProgramEnvParameter4fARB },
{ "glProgramLocalParameter4fARB"  , (void **)&pglProgramLocalParameter4fARB },
{ NULL, NULL }
};

static dllfunc_t vbofuncs[] =
{
{ "glBindBufferARB"    , (void **)&pglBindBufferARB },
{ "glDeleteBuffersARB" , (void **)&pglDeleteBuffersARB },
{ "glGenBuffersARB"    , (void **)&pglGenBuffersARB },
{ "glIsBufferARB"      , (void **)&pglIsBufferARB },
{ "glMapBufferARB"     , (void **)&pglMapBufferARB },
{ "glUnmapBufferARB"   , (void **)&pglUnmapBufferARB },
{ "glBufferDataARB"    , (void **)&pglBufferDataARB },
{ "glBufferSubDataARB" , (void **)&pglBufferSubDataARB },
{ NULL, NULL}
};

static dllfunc_t occlusionfunc[] =
{
{ "glGenQueriesARB"        , (void **)&pglGenQueriesARB },
{ "glDeleteQueriesARB"     , (void **)&pglDeleteQueriesARB },
{ "glIsQueryARB"           , (void **)&pglIsQueryARB },
{ "glBeginQueryARB"        , (void **)&pglBeginQueryARB },
{ "glEndQueryARB"          , (void **)&pglEndQueryARB },
{ "glGetQueryivARB"        , (void **)&pglGetQueryivARB },
{ "glGetQueryObjectivARB"  , (void **)&pglGetQueryObjectivARB },
{ "glGetQueryObjectuivARB" , (void **)&pglGetQueryObjectuivARB },
{ NULL, NULL }
};

static dllfunc_t texturecompressionfuncs[] =
{
{ "glCompressedTexImage3DARB"    , (void **)&pglCompressedTexImage3DARB },
{ "glCompressedTexImage2DARB"    , (void **)&pglCompressedTexImage2DARB },
{ "glCompressedTexImage1DARB"    , (void **)&pglCompressedTexImage1DARB },
{ "glCompressedTexSubImage3DARB" , (void **)&pglCompressedTexSubImage3DARB },
{ "glCompressedTexSubImage2DARB" , (void **)&pglCompressedTexSubImage2DARB },
{ "glCompressedTexSubImage1DARB" , (void **)&pglCompressedTexSubImage1DARB },
{ "glGetCompressedTexImageARB"   , (void **)&pglGetCompressedTexImage },
{ NULL, NULL }
};

static dllfunc_t arbfbofuncs[] =
{
//{ "glIsRenderbuffer"                      , (void **)&pglIsRenderbuffer },
{ "glBindRenderbuffer"                    , (void **)&pglBindRenderbuffer },
{ "glDeleteRenderbuffers"                 , (void **)&pglDeleteRenderbuffers },
{ "glGenRenderbuffers"                    , (void **)&pglGenRenderbuffers },
{ "glRenderbufferStorage"                 , (void **)&pglRenderbufferStorage },
//{ "glGetRenderbufferParameteriv"          , (void **)&pglGetRenderbufferParameteriv },
//{ "glIsFramebuffer"                       , (void **)&pglIsFramebuffer },
{ "glBindFramebuffer"                     , (void **)&pglBindFramebuffer },
{ "glDeleteFramebuffers"                  , (void **)&pglDeleteFramebuffers },
{ "glGenFramebuffers"                     , (void **)&pglGenFramebuffers },
//{ "glCheckFramebufferStatus"              , (void **)&pglCheckFramebufferStatus },
//{ "glFramebufferTexture1D"                , (void **)&pglFramebufferTexture1D },
{ "glFramebufferTexture2D"                , (void **)&pglFramebufferTexture2D },
//{ "glFramebufferTexture3D"                , (void **)&pglFramebufferTexture3D },
{ "glFramebufferRenderbuffer"             , (void **)&pglFramebufferRenderbuffer },
//{ "glGetFramebufferAttachmentParameteriv" , (void **)&pglGetFramebufferAttachmentParameteriv },
//{ "glGenerateMipmap"                      , (void **)&pglGenerateMipmap },
{ NULL, NULL}
};

static dllfunc_t wglproc_funcs[] =
{
#ifdef _WIN32
{ "wglGetProcAddress"  , (void **)&pwglGetProcAddress },
#else
{ "glXGetProcAddress"  , (void **)&pwglGetProcAddress },
#endif
{ NULL, NULL }
};

static dllhandle_t opengl_dll = NULL;

/*
=================
GL_SetExtension
=================
*/
void GL_SetExtension( int r_ext, int enable )
{
	if( r_ext >= 0 && r_ext < R_EXTCOUNT )
		glConfig.extension[r_ext] = enable ? GL_TRUE : GL_FALSE;
	else ALERT( at_error, "GL_SetExtension: invalid extension %d\n", r_ext );
}

/*
=================
GL_Support
=================
*/
bool GL_Support( int r_ext )
{
	if( r_ext >= 0 && r_ext < R_EXTCOUNT )
		return glConfig.extension[r_ext] ? true : false;
	ALERT( at_error, "GL_Support: invalid extension %d\n", r_ext );
	return false;		
}

/*
=================
GL_GetProcAddress
=================
*/
void *GL_GetProcAddress( const char *name )
{
	void	*p = NULL;

	if( pwglGetProcAddress != NULL )
		p = (void *)pwglGetProcAddress( name );
	if( !p ) p = (void *)Sys_GetProcAddress( opengl_dll, name );

	return p;
}

/*
=================
GL_CheckExtension
=================
*/
void GL_CheckExtension( const char *name, const dllfunc_t *funcs, int r_ext )
{
	const dllfunc_t	*func;

	ALERT( at_aiconsole, "GL_CheckExtension: %s ", name );

	if(( name[2] == '_' || name[3] == '_' ) && !Q_strstr( glConfig.extensions_string, name ))
	{
		GL_SetExtension( r_ext, false );	// update render info
		ALERT( at_aiconsole, "- ^1failed\n" );
		return;
	}

	// clear exports
	for( func = funcs; func && func->name; func++ )
		*func->func = NULL;

	GL_SetExtension( r_ext, true ); // predict extension state
	for( func = funcs; func && func->name != NULL; func++ )
	{
		// functions are cleared before all the extensions are evaluated
		if(!(*func->func = (void *)GL_GetProcAddress( func->name )))
        {
			GL_SetExtension( r_ext, false ); // one or more functions are invalid, extension will be disabled
			ALERT( at_aiconsole, "WARNING: %s - ^1missing\n", func->name );
        }
    }

	if( GL_Support( r_ext ))
		ALERT( at_aiconsole, "- ^2enabled\n" );
}

static void GL_InitExtensions( void )
{
	// initialize gl extensions
	GL_CheckExtension( "OpenGL 1.1.0", opengl_110funcs, R_OPENGL_110 );

	// get our various GL strings
	glConfig.vendor_string = pglGetString( GL_VENDOR );
	glConfig.renderer_string = pglGetString( GL_RENDERER );
	glConfig.version_string = pglGetString( GL_VERSION );
	glConfig.extensions_string = pglGetString( GL_EXTENSIONS );

	// initalize until base opengl functions loaded
	GL_CheckExtension( "OpenGL ProcAddress", wglproc_funcs, R_WGL_PROCADDRESS );

	GL_CheckExtension( "glDrawRangeElements", drawrangeelementsfuncs, R_DRAW_RANGEELEMENTS_EXT );

	if( !GL_Support( R_DRAW_RANGEELEMENTS_EXT ))
		GL_CheckExtension( "GL_EXT_draw_range_elements", drawrangeelementsextfuncs, R_DRAW_RANGEELEMENTS_EXT );

	// multitexture
	glConfig.max_texture_units = 1;
	GL_CheckExtension( "GL_ARB_multitexture", multitexturefuncs, R_ARB_MULTITEXTURE );

	if( GL_Support( R_ARB_MULTITEXTURE ))
	{
		pglGetIntegerv( GL_MAX_TEXTURE_UNITS_ARB, &glConfig.max_texture_units );
		GL_CheckExtension( "GL_ARB_texture_env_combine", NULL, R_ENV_COMBINE_EXT );

		if( !GL_Support( R_ENV_COMBINE_EXT ))
			GL_CheckExtension( "GL_EXT_texture_env_combine", NULL, R_ENV_COMBINE_EXT );

		if( GL_Support( R_ENV_COMBINE_EXT ))
			GL_CheckExtension( "GL_ARB_texture_env_dot3", NULL, R_DOT3_ARB_EXT );
	}
	else
	{
		GL_CheckExtension( "GL_SGIS_multitexture", sgis_multitexturefuncs, R_ARB_MULTITEXTURE );
		if( GL_Support( R_ARB_MULTITEXTURE )) glConfig.max_texture_units = 2;
	}

	if( glConfig.max_texture_units == 1 )
		GL_SetExtension( R_ARB_MULTITEXTURE, false );

	// 3d texture support
	GL_CheckExtension( "GL_EXT_texture3D", texture3dextfuncs, R_TEXTURE_3D_EXT );

	if( GL_Support( R_TEXTURE_3D_EXT ))
	{
		pglGetIntegerv( GL_MAX_3D_TEXTURE_SIZE, &glConfig.max_3d_texture_size );

		if( glConfig.max_3d_texture_size < 32 )
		{
			GL_SetExtension( R_TEXTURE_3D_EXT, false );
			ALERT( at_error, "GL_EXT_texture3D reported bogus GL_MAX_3D_TEXTURE_SIZE, disabled\n" );
		}
	}

	GL_CheckExtension( "GL_SGIS_generate_mipmap", NULL, R_SGIS_MIPMAPS_EXT );

	// hardware cubemaps
	GL_CheckExtension( "GL_ARB_texture_cube_map", NULL, R_TEXTURECUBEMAP_EXT );

	if( GL_Support( R_TEXTURECUBEMAP_EXT ))
		pglGetIntegerv( GL_MAX_CUBE_MAP_TEXTURE_SIZE_ARB, &glConfig.max_cubemap_size );

	// point particles extension
	GL_CheckExtension( "GL_EXT_point_parameters", pointparametersfunc, R_EXT_POINTPARAMETERS );

#ifdef __ANDROID__
	GL_CheckExtension( "GL_OES_texture_npot", NULL, R_ARB_TEXTURE_NPOT_EXT );
#else
	GL_CheckExtension( "GL_ARB_texture_non_power_of_two", NULL, R_ARB_TEXTURE_NPOT_EXT );
#endif
	GL_CheckExtension( "GL_ARB_texture_compression", texturecompressionfuncs, R_TEXTURE_COMPRESSION_EXT );
	GL_CheckExtension( "glDrawArrays", compiledvertexarrayfuncs, R_CUSTOM_VERTEX_ARRAY_EXT );

	if( !GL_Support( R_CUSTOM_VERTEX_ARRAY_EXT ))
		GL_CheckExtension( "GL_SGI_compiled_vertex_array", compiledvertexarrayfuncs, R_CUSTOM_VERTEX_ARRAY_EXT );

	GL_CheckExtension( "GL_EXT_texture_edge_clamp", NULL, R_CLAMPTOEDGE_EXT );

	if( !GL_Support( R_CLAMPTOEDGE_EXT ))
		GL_CheckExtension("GL_SGIS_texture_edge_clamp", NULL, R_CLAMPTOEDGE_EXT );

	glConfig.max_texture_anisotropy = 0.0f;
	GL_CheckExtension( "GL_EXT_texture_filter_anisotropic", NULL, R_ANISOTROPY_EXT );

	if( GL_Support( R_ANISOTROPY_EXT ))
		pglGetFloatv( GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &glConfig.max_texture_anisotropy );

	GL_CheckExtension( "GL_EXT_texture_lod_bias", NULL, R_TEXTURE_LODBIAS );
	if( GL_Support( R_TEXTURE_LODBIAS ))
		pglGetFloatv( GL_MAX_TEXTURE_LOD_BIAS_EXT, &glConfig.max_texture_lodbias );

	GL_CheckExtension( "GL_ARB_texture_border_clamp", NULL, R_CLAMP_TEXBORDER_EXT );

	GL_CheckExtension( "GL_EXT_blend_minmax", blendequationfuncs, R_BLEND_MINMAX_EXT );
	GL_CheckExtension( "GL_EXT_blend_subtract", blendequationfuncs, R_BLEND_SUBTRACT_EXT );

	GL_CheckExtension( "glStencilOpSeparate", gl2separatestencilfuncs, R_SEPARATESTENCIL_EXT );
	if( !GL_Support( R_SEPARATESTENCIL_EXT ))
		GL_CheckExtension("GL_ATI_separate_stencil", atiseparatestencilfuncs, R_SEPARATESTENCIL_EXT );

	GL_CheckExtension( "GL_EXT_stencil_two_side", stenciltwosidefuncs, R_STENCILTWOSIDE_EXT );
	GL_CheckExtension( "GL_ARB_vertex_buffer_object", vbofuncs, R_ARB_VERTEX_BUFFER_OBJECT_EXT );

	// we don't care if it's an extension or not, they are identical functions, so keep it simple in the rendering code
	if( pglDrawRangeElementsEXT == NULL ) pglDrawRangeElementsEXT = pglDrawRangeElements;

	GL_CheckExtension( "GL_ARB_vertex_program", cgprogramfuncs, R_VERTEX_PROGRAM_EXT );
	GL_CheckExtension( "GL_ARB_fragment_program", cgprogramfuncs, R_FRAGMENT_PROGRAM_EXT );
	GL_CheckExtension( "GL_ARB_texture_env_add", NULL, R_TEXTURE_ENV_ADD_EXT );

	// vp and fp shaders
	GL_CheckExtension( "GL_ARB_shader_objects", shaderobjectsfuncs, R_SHADER_OBJECTS_EXT );
	GL_CheckExtension( "GL_ARB_shading_language_100", NULL, R_SHADER_GLSL100_EXT );
	GL_CheckExtension( "GL_ARB_vertex_shader", vertexshaderfuncs, R_VERTEX_SHADER_EXT );
	GL_CheckExtension( "GL_ARB_fragment_shader", NULL, R_FRAGMENT_SHADER_EXT );

	GL_CheckExtension( "GL_ARB_depth_texture", NULL, R_DEPTH_TEXTURE );
	GL_CheckExtension( "GL_ARB_shadow", NULL, R_SHADOW_EXT );

	// occlusion queries
	GL_CheckExtension( "GL_ARB_occlusion_query", occlusionfunc, R_OCCLUSION_QUERIES_EXT );

	// rectangle textures support
	if( Q_strstr( glConfig.extensions_string, "GL_NV_texture_rectangle" ))
	{
		glConfig.texRectangle = GL_TEXTURE_RECTANGLE_NV;
		pglGetIntegerv( GL_MAX_RECTANGLE_TEXTURE_SIZE_NV, &glConfig.max_2d_rectangle_size );
	}
	else if( Q_strstr( glConfig.extensions_string, "GL_EXT_texture_rectangle" ))
	{
		glConfig.texRectangle = GL_TEXTURE_RECTANGLE_EXT;
		pglGetIntegerv( GL_MAX_RECTANGLE_TEXTURE_SIZE_EXT, &glConfig.max_2d_rectangle_size );
	}
	else glConfig.texRectangle = glConfig.max_2d_rectangle_size = 0; // no rectangle

	glConfig.max_2d_texture_size = 0;
	pglGetIntegerv( GL_MAX_TEXTURE_SIZE, &glConfig.max_2d_texture_size );
	if( glConfig.max_2d_texture_size <= 0 ) glConfig.max_2d_texture_size = 256;

	// software mipmap generator does wrong result with NPOT textures ...
	if( !GL_Support( R_SGIS_MIPMAPS_EXT ))
		GL_SetExtension( R_ARB_TEXTURE_NPOT_EXT, false );

	// FBO support
#ifdef __ANDROID__
	GL_CheckExtension( "GL_OES_framebuffer_object", arbfbofuncs, R_FRAMEBUFFER_OBJECT );
#else
	GL_CheckExtension( "GL_ARB_framebuffer_object", arbfbofuncs, R_FRAMEBUFFER_OBJECT );
#endif

   // GL_SetExtension( R_FRAMEBUFFER_OBJECT, true );
	// Paranoia OpenGL32.dll may be eliminate shadows. Run special check for it
	GL_CheckExtension( "PARANOIA_HACKS_V1", NULL, R_PARANOIA_EXT );
}

/*
===============
GL_SetDefaultState
===============
*/
static void GL_SetDefaultState( void )
{
	if( r_stencilbits->value != 0 )
		glState.stencilEnabled = true;
	else glState.stencilEnabled = false;

	glState.frameBuffer = FBO_MAIN;
}

static void GL_CompileFragmentProgram( const char *source, size_t source_size, unsigned int *shader )
{
	pglEnable( GL_FRAGMENT_PROGRAM_ARB );

	pglGenProgramsARB( 1, shader );

	pglBindProgramARB( GL_FRAGMENT_PROGRAM_ARB, *shader );
	pglProgramStringARB( GL_FRAGMENT_PROGRAM_ARB, GL_PROGRAM_FORMAT_ASCII_ARB, source_size, source );

	int isNative = 0;
	pglGetProgramivARB( GL_FRAGMENT_PROGRAM_ARB, GL_PROGRAM_UNDER_NATIVE_LIMITS_ARB, &isNative );

	if( !isNative ) ALERT( at_warning, "Fragment program is above native limits!\n" );
	pglDisable( GL_FRAGMENT_PROGRAM_ARB );
}

/*
 * GLSL 1.20 PBR foundation.
 * This program is compiled on request; material binding and draw integration
 * are added by the subsequent renderer stages.
 */
static const char glsl120_pbr_vertex[] =
	"#version 120\n"
	"varying vec3 vViewPosition;\n"
	"varying vec3 vViewNormal;\n"
	"varying vec2 vTexCoord;\n"
	"varying vec2 vLightmapCoord;\n"
	"void main()\n"
	"{\n"
	"    vec4 viewPosition = gl_ModelViewMatrix * gl_Vertex;\n"
	"    gl_Position = gl_ProjectionMatrix * viewPosition;\n"
	"    vViewPosition = viewPosition.xyz;\n"
	"    vViewNormal = normalize(gl_NormalMatrix * gl_Normal);\n"
	"    vTexCoord = gl_MultiTexCoord0.st;\n"
	"    vLightmapCoord = gl_MultiTexCoord1.st;\n"
	"}\n";

static const char glsl120_pbr_fragment[] =
	"#version 120\n"
	"uniform sampler2D uAlbedoMap;\n"
	"uniform sampler2D uNormalMap;\n"
	"uniform sampler2D uMetallicMap;\n"
	"uniform sampler2D uRoughnessMap;\n"
	"uniform sampler2D uAOMap;\n"
	"uniform sampler2D uSpecularMap;\n"
	"uniform sampler2D uLightmap;\n"
	"uniform sampler2D uEmissiveMap;\n"
	"uniform samplerCube uEnvironmentMap;\n"
	"uniform vec3 uBaseColor;\n"
	"uniform vec3 uLightDirection;\n"
	"uniform vec3 uLightColor;\n"
	"uniform vec3 uAmbientColor;\n"
	"uniform vec3 uCameraPosition;\n"
	"uniform float uMetallic;\n"
	"uniform float uRoughness;\n"
	"uniform float uAO;\n"
	"uniform float uUseNormalMap;\n"
	"uniform float uUseMetallicMap;\n"
	"uniform float uUseRoughnessMap;\n"
	"uniform float uUseAOMap;\n"
	"uniform float uUseSpecularMap;\n"
	"uniform float uUseLightmap;\n"
	"uniform float uUseEmissiveMap;\n"
	"uniform float uUseEnvironmentMap;\n"
	"varying vec3 vViewPosition;\n"
	"varying vec3 vViewNormal;\n"
	"varying vec2 vTexCoord;\n"
	"varying vec2 vLightmapCoord;\n"
	"const float PI = 3.14159265359;\n"
	"vec3 getNormal()\n"
	"{\n"
	"    vec3 N = normalize(vViewNormal);\n"
	"    if (uUseNormalMap < 0.5) return N;\n"
	"    vec3 dp1 = dFdx(vViewPosition);\n"
	"    vec3 dp2 = dFdy(vViewPosition);\n"
	"    vec2 duv1 = dFdx(vTexCoord);\n"
	"    vec2 duv2 = dFdy(vTexCoord);\n"
	"    vec3 T = normalize(dp1 * duv2.y - dp2 * duv1.y);\n"
	"    vec3 B = normalize(-dp1 * duv2.x + dp2 * duv1.x);\n"
	"    vec3 mapN = texture2D(uNormalMap, vTexCoord).xyz * 2.0 - 1.0;\n"
	"    return normalize(mat3(T, B, N) * mapN);\n"
	"}\n"
	"void main()\n"
	"{\n"
	"    vec3 albedo = texture2D(uAlbedoMap, vTexCoord).rgb * uBaseColor;\n"
	"    float metallic = clamp(uMetallic, 0.0, 1.0);\n"
	"    float roughness = clamp(uRoughness, 0.04, 1.0);\n"
	"    float ao = clamp(uAO, 0.0, 1.0);\n"
	"    if (uUseMetallicMap > 0.5) metallic *= texture2D(uMetallicMap, vTexCoord).r;\n"
	"    if (uUseRoughnessMap > 0.5) roughness *= texture2D(uRoughnessMap, vTexCoord).r;\n"
	"    if (uUseAOMap > 0.5) ao *= texture2D(uAOMap, vTexCoord).r;\n"
	"    vec3 N = getNormal();\n"
	"    vec3 V = normalize(-vViewPosition);\n"
	"    vec3 L = normalize(uLightDirection);\n"
	"    vec3 H = normalize(V + L);\n"
	"    float NdotL = max(dot(N, L), 0.0);\n"
	"    float NdotV = max(dot(N, V), 0.001);\n"
	"    float NdotH = max(dot(N, H), 0.0);\n"
	"    float VdotH = max(dot(V, H), 0.0);\n"
	"    float a = roughness * roughness;\n"
	"    float a2 = a * a;\n"
	"    float d = NdotH * NdotH * (a2 - 1.0) + 1.0;\n"
	"    float D = a2 / max(PI * d * d, 0.0001);\n"
	"    float k = (roughness + 1.0) * (roughness + 1.0) / 8.0;\n"
	"    float Gv = NdotV / (NdotV * (1.0 - k) + k);\n"
	"    float Gl = NdotL / (NdotL * (1.0 - k) + k);\n"
	"    vec3 dielectricF0 = vec3(0.04);\n"
	"    if (uUseSpecularMap > 0.5) dielectricF0 = texture2D(uSpecularMap, vTexCoord).rgb;\n"
	"    vec3 F0 = mix(dielectricF0, albedo, metallic);\n"
	"    vec3 F = F0 + (1.0 - F0) * pow(1.0 - VdotH, 5.0);\n"
	"    vec3 specular = (D * Gv * Gl * F) / max(4.0 * NdotV * NdotL, 0.001);\n"
	"    vec3 diffuse = (1.0 - F) * (1.0 - metallic) * albedo / PI;\n"
	"    vec3 directLight = (diffuse + specular) * uLightColor * NdotL;\n"
	"    vec3 ambient = uAmbientColor * albedo * ao;\n"
	"    if (uUseLightmap > 0.5) ambient *= texture2D(uLightmap, vLightmapCoord).rgb;\n"
	"    if (uUseEnvironmentMap > 0.5)\n"
	"    {\n"
	"        vec3 reflected = textureCube(uEnvironmentMap, reflect(-V, N)).rgb;\n"
	"        ambient += reflected * F * (1.0 - roughness * 0.7) * ao;\n"
	"    }\n"
	"    vec3 emissive = vec3(0.0);\n"
	"    if (uUseEmissiveMap > 0.5) emissive = texture2D(uEmissiveMap, vTexCoord).rgb;\n"
	"    vec3 color = directLight + ambient + emissive;\n"
	"    color = color / (color + vec3(1.0));\n"
	"    color = pow(max(color, vec3(0.0)), vec3(1.0 / 2.2));\n"
	"    gl_FragColor = vec4(color, 1.0);\n"
	"}\n";

static bool GL_CompileGLSLShader( GLenum type, const char *source, GLhandleARB *shader )
{
	GLint compiled = 0;
	GLint logLength = 0;
	GLcharARB log[1024];

	*shader = pglCreateShaderObjectARB( type );
	if( !*shader ) return false;

	const GLcharARB *shaderSource = (const GLcharARB *)source;
	pglShaderSourceARB( *shader, 1, &shaderSource, NULL );
	pglCompileShaderARB( *shader );
	pglGetObjectParameterivARB( *shader, GL_OBJECT_COMPILE_STATUS_ARB, &compiled );

	if( !compiled )
	{
		pglGetObjectParameterivARB( *shader, GL_OBJECT_INFO_LOG_LENGTH_ARB, &logLength );
		if( logLength > 1 )
		{
			GLsizei written = 0;
			pglGetInfoLogARB( *shader, sizeof( log ), &written, log );
			log[sizeof( log ) - 1] = '\0';
			ALERT( at_warning, "GLSL 1.20 shader compilation failed: %s\n", log );
		}
		pglDeleteObjectARB( *shader );
		*shader = 0;
		return false;
	}

	return true;
}

static void GL_SetPBRSampler( GLhandleARB program, const char *name, GLint unit )
{
	GLint location = pglGetUniformLocationARB( program, (const GLcharARB *)name );
	if( location >= 0 ) pglUniform1iARB( location, unit );
}

static void GL_InitPBRSamplers( GLhandleARB program )
{
	pglUseProgramObjectARB( program );
	GL_SetPBRSampler( program, "uAlbedoMap", 0 );
	GL_SetPBRSampler( program, "uNormalMap", 1 );
	GL_SetPBRSampler( program, "uMetallicMap", 2 );
	GL_SetPBRSampler( program, "uRoughnessMap", 3 );
	GL_SetPBRSampler( program, "uAOMap", 4 );
	GL_SetPBRSampler( program, "uSpecularMap", 5 );
	GL_SetPBRSampler( program, "uLightmap", 6 );
	GL_SetPBRSampler( program, "uEmissiveMap", 7 );
	GL_SetPBRSampler( program, "uEnvironmentMap", 8 );
	pglUseProgramObjectARB( 0 );
}

static bool GL_InitGLSL120PBR( void )
{
	const char *version;
	int major = 0, minor = 0;
	GLhandleARB vertex = 0, fragment = 0, program = 0;
	GLint linked = 0;

	if( !r_glsl120 || r_glsl120->value == 0.0f )
		return false;

	if( !GL_Support( R_SHADER_OBJECTS_EXT ) ||
		!GL_Support( R_SHADER_GLSL100_EXT ) ||
		!GL_Support( R_VERTEX_SHADER_EXT ) ||
		!GL_Support( R_FRAGMENT_SHADER_EXT ))
	{
		ALERT( at_warning, "r_glsl120: GLSL shader extensions are unavailable.\n" );
		return false;
	}

	// The PBR fragment shader currently uses nine texture samplers.
	// Check the fragment-stage limit separately from fixed-function texture units.
	{
		GLint maxFragmentTextureUnits = 0;
		pglGetIntegerv( GL_MAX_TEXTURE_IMAGE_UNITS_ARB, &maxFragmentTextureUnits );
		if( maxFragmentTextureUnits < 9 )
		{
			ALERT( at_warning, "r_glsl120: PBR requires 9 fragment texture units; hardware reports %d.\n",
				maxFragmentTextureUnits );
			return false;
		}
	}

	version = (const char *)pglGetString( 0x8B8C ); // GL_SHADING_LANGUAGE_VERSION
	if( !version || sscanf( version, "%d.%d", &major, &minor ) != 2 ||
		( major < 1 || ( major == 1 && minor < 20 )))
	{
		ALERT( at_warning, "r_glsl120: GLSL 1.20 is not supported (reported: %s).\n",
			version ? version : "unknown" );
		return false;
	}

	if( !GL_CompileGLSLShader( GL_VERTEX_SHADER_ARB, glsl120_pbr_vertex, &vertex ))
		return false;

	if( !GL_CompileGLSLShader( GL_FRAGMENT_SHADER_ARB, glsl120_pbr_fragment, &fragment ))
	{
		pglDeleteObjectARB( vertex );
		return false;
	}

	program = pglCreateProgramObjectARB();
	if( !program )
	{
		pglDeleteObjectARB( vertex );
		pglDeleteObjectARB( fragment );
		return false;
	}

	pglAttachObjectARB( program, vertex );
	pglAttachObjectARB( program, fragment );
	pglLinkProgramARB( program );
	pglGetObjectParameterivARB( program, GL_OBJECT_LINK_STATUS_ARB, &linked );

	pglDeleteObjectARB( vertex );
	pglDeleteObjectARB( fragment );

	if( !linked )
	{
		GLint logLength = 0;
		GLcharARB log[1024];
		pglGetObjectParameterivARB( program, GL_OBJECT_INFO_LOG_LENGTH_ARB, &logLength );
		if( logLength > 1 )
		{
			GLsizei written = 0;
			pglGetInfoLogARB( program, sizeof( log ), &written, log );
			log[sizeof( log ) - 1] = '\0';
			ALERT( at_warning, "GLSL 1.20 PBR program link failed: %s\n", log );
		}
		pglDeleteObjectARB( program );
		return false;
	}

	GL_InitPBRSamplers( program );
	cg.glsl120_pbr = program;
	ALERT( at_console, "GLSL 1.20 PBR foundation compiled successfully.\n" );
	return true;
}

static void GL_InitPrograms( void )
{
	memset( &cg, 0, sizeof( cg ));

	if( GL_Support( R_FRAGMENT_PROGRAM_EXT ))
	{
		GL_CompileFragmentProgram( fp_screen_source, sizeof( fp_screen_source ) - 1, &cg.screen_shader );
		GL_CompileFragmentProgram( fp_shadow_source, sizeof( fp_shadow_source ) - 1, &cg.shadow_shader );
		GL_CompileFragmentProgram( fp_liquid_source, sizeof( fp_liquid_source ) - 1, &cg.liquid_shader );

		GL_CompileFragmentProgram( fp_decal0_source, sizeof( fp_decal0_source ) - 1, &cg.decal0_shader );
		GL_CompileFragmentProgram( fp_decal1_source, sizeof( fp_decal1_source ) - 1, &cg.decal1_shader );
		GL_CompileFragmentProgram( fp_decal2_source, sizeof( fp_decal2_source ) - 1, &cg.decal2_shader );
		GL_CompileFragmentProgram( fp_decal3_source, sizeof( fp_decal3_source ) - 1, &cg.decal3_shader );
	}

	GL_InitGLSL120PBR();
}

static void GL_FreePorgrams( void )
{
	if( cg.screen_shader ) pglDeleteProgramsARB( 1, &cg.screen_shader );
	if( cg.shadow_shader ) pglDeleteProgramsARB( 1, &cg.shadow_shader );
	if( cg.liquid_shader ) pglDeleteProgramsARB( 1, &cg.liquid_shader );

	if( cg.decal0_shader ) pglDeleteProgramsARB( 1, &cg.decal0_shader );
	if( cg.decal1_shader ) pglDeleteProgramsARB( 1, &cg.decal1_shader );
	if( cg.decal2_shader ) pglDeleteProgramsARB( 1, &cg.decal2_shader );
	if( cg.decal3_shader ) pglDeleteProgramsARB( 1, &cg.decal3_shader );
	if( cg.glsl120_pbr ) pglDeleteObjectARB( cg.glsl120_pbr );
	cg.glsl120_pbr = 0;
	if( GL_Support( R_SHADER_OBJECTS_EXT ) && pglUseProgramObjectARB )
		pglUseProgramObjectARB( 0 );
}

void R_CreateSpotLightTexture( void )
{
#ifdef EXTERNAL_SPOTLIGHT_TEXTURE
	tr.spotlightTexture = LOAD_TEXTURE( "gfx/flashlight.tga", NULL, 0, TF_SPOTLIGHT|TF_STATIC );
#else
	int width = 64, height = 64;
	byte *data = new byte[width*height*4];
	byte *p = data;

	for( int i = 0; i < height; i++ )
	{
		float dy = (height * 0.5f - i + 0.5f) / (height * 0.5f);

		for( int j = 0; j < width; j++ )
		{
			float dx = (width * 0.5f - j + 0.5f) / (width * 0.5f);
			float r = cos( M_PI / 2.0f * sqrt(dx * dx + dy * dy));
			float c;

			r = (r < 0) ? 0 : r * r;
			c = 0xFF * r;
			p[0] = (c <= 0xFF) ? c : 0xFF;
			p[1] = (c <= 0xFF) ? c : 0xFF;
			p[2] = (c <= 0xFF) ? c : 0xFF;
			p[3] = (c <= 0xff) ? c : 0xFF;
			p += 4;
		}
	}

	tr.spotlightTexture = CREATE_TEXTURE( "*spotlight", width, height, data, TF_SPOTLIGHT|TF_STATIC ); 

	delete [] data;
#endif
}

void R_CreateNoiseTexture( void )
{
	int noise_map_size = 64 * 64 * 64;
	int noise_size = noise_map_size * 4;
	float *data = new float[noise_size];
	float *p = data;

	init_noise();

	for( int i = 0; i < noise_map_size; i += 4 )
	{
		for( int j = 0; j < 3; j++ )
		{
			float x = i+j + sin( i+j );
			float y = i+j + cos( i+j );
			*p++ = noise( x, y, i+j );
		}
	}

	// water ripples texture
	tr.noiseTexture = CREATE_TEXTURE( "*noise3D", 64, 64, data, TF_TEXTURE_3D|TF_NOMIPMAP|TF_STATIC ); 

	delete [] data;
}

void R_CreateFogTextures( void )
{
	byte data1D[128*4];
	byte data2D[128*128*4];
	float intensity;
	Vector v;
	int d;

	if( tr.fogTexture2D && tr.fogTexture1D )
		return;

	int size = 128;
	int halfsize = size / 2;

	for( int x = 0; x < 128; x++ )
	{
		for( int y = 0; y < 128; y++ )
		{
			v[0] = x - 63.5f;
			v[1] = y - 63.5f;

			if( x == 0 || x == 127 || y == 0 || y == 127 )
				intensity = 0;
			else
			{
				float len = bound( 0.0, v.Length2D() / halfsize, 1.0 );
				intensity = exp( -len * 5.0 ) * 300.0f;
			}

			d = bound( 0, intensity, 255 );
			data2D[(y * size + x) * 4 + 0] = 255;
			data2D[(y * size + x) * 4 + 1] = 255;
			data2D[(y * size + x) * 4 + 2] = 255;
			data2D[(y * size + x) * 4 + 3] = d;
		}
	}

	for( int z = 0; z < 128; z++ )
	{
		v[2] = z - 63.5f;

		if( z == 0 || z == 127 )
			intensity = 0;
		else
		{
			float len = bound( 0.0, sqrtf( v[2] * v[2] ) / halfsize, 1.0 );
			intensity = exp( -len * 5.0 ) * 300.0f;
		}

		d = bound( 0, intensity, 255 );
		data1D[z * 4 + 0] = 255;
		data1D[z * 4 + 1] = 255;
		data1D[z * 4 + 2] = 255;
		data1D[z * 4 + 3] = d;
	}

	tr.fogTexture2D = CREATE_TEXTURE( "*fogtex2d", 128, 128, data2D, TF_UNCOMPRESSED|TF_NOMIPMAP|TF_CLAMP|TF_HAS_ALPHA );
	tr.fogTexture1D = CREATE_TEXTURE( "*fogtex1d", 128, 0, data1D, TF_UNCOMPRESSED|TF_NOMIPMAP|TF_CLAMP|TF_TEXTURE_1D|TF_HAS_ALPHA );	
}

static void GL_InitTextures( void )
{
	// NOTE: these textures already created by engine
	// get their texturenums for local using
	tr.cinTexture = FIND_TEXTURE( "*cintexture" );      	// cinematic texture
	tr.skyTexture = FIND_TEXTURE( "*sky" );			// default sky texture
	tr.whiteTexture = FIND_TEXTURE( "*white" );
	tr.grayTexture = FIND_TEXTURE( "*gray" );
	tr.blackTexture = FIND_TEXTURE( "*black" );
	tr.defaultTexture = FIND_TEXTURE( "*default" );   	// use for bad textures
	tr.particleTexture = FIND_TEXTURE( "*particle" );		// particle texture
	tr.particleTexture2 = FIND_TEXTURE( "*particle2" );	// unsmoothed particle texture
	tr.dlightTexture = FIND_TEXTURE( "*dlight" );
	tr.dlightTexture2 = FIND_TEXTURE( "*dlight2" );
	tr.attenuationTexture = FIND_TEXTURE( "*atten" );
	tr.attenuationTexture2 = FIND_TEXTURE( "*atten2" );
	tr.attenuationTexture3 = FIND_TEXTURE( "*atten3" );
	tr.attenuationTexture3D = FIND_TEXTURE( "*atten3D" );
	tr.attenuationStubTexture = FIND_TEXTURE( "*attnno" );	// stub for PCF shader
	tr.normalizeTexture = FIND_TEXTURE( "*normalize" );
	tr.dlightCubeTexture = FIND_TEXTURE( "*whiteCube" );	// FIX: used white image (identity brightness)
	tr.chromeTexture = LOAD_TEXTURE( "gfx/chrome.tga", NULL, 0, 0 );

	R_CreateSpotLightTexture();

	R_CreateNoiseTexture();

	R_CreateFogTextures();
}

/*
==================
R_Init
==================
*/
bool R_Init( void )
{
#ifdef _WIN32
	if( !Sys_LoadLibrary( "*opengl32.dll", &opengl_dll ))
	{
		g_fRenderInitialized = FALSE;
		return false;
	}
#elif defined __ANDROID__
	// libxash.so exports nanogl wrapper functions
	if( !Sys_LoadLibrary( "*libxash.so", &opengl_dll ))
	{
		g_fRenderInitialized = FALSE;
		ALERT( at_aiconsole, "Failed to load opengl library!\n" );
		return false;
	}
#else
	if( !Sys_LoadLibrary( "*libGL.so.1", &opengl_dll ))
    {
        g_fRenderInitialized = FALSE;
        ALERT( at_aiconsole, "Failed to load opengl library!\n" );
        return false;
	}
#endif

#ifdef XASH_GLES
	R_BuildQuadIndex();
#endif
	GL_SetDefaultState();
	GL_InitExtensions();
	GL_InitPrograms();
	GL_InitTextures();

	R_InitWeather();

	pglPointSize( 10.0f );

	g_pParticleSystems = new CParticleSystemManager();

	return true;
}

void R_VidInit( void )
{

	// Disable fbo extension by cvar
	// It is badly implemented somewhere
	if( GL_Support( R_FRAMEBUFFER_OBJECT ) )
		if( !r_use_fbo->value )
			GL_SetExtension( R_FRAMEBUFFER_OBJECT, false );

	R_NewMap ();
}

/*
===============
R_Shutdown
===============
*/
void R_Shutdown( void )
{
	if( !opengl_dll ) return;

	if( g_pParticleSystems )
	{
		delete g_pParticleSystems;
		g_pParticleSystems = NULL;
	}

	R_FreeCinematics();
	GL_FreePorgrams();
	R_ResetWeather();

	Sys_FreeLibrary( &opengl_dll );

	// now all extensions are disabled
	memset( glConfig.extension, 0, sizeof( glConfig.extension[0] ) * R_EXTCOUNT );
}
