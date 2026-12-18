/*
 * r_glsl.cpp - optional GLSL program lifecycle and Studio matrix binding.
 *
 * The legacy renderer remains the fallback. The Studio program uses explicit
 * vertex attributes on both desktop GLSL 1.20 and GLES GLSL ES 1.00.
 */
#include "hud.h"
#include "r_local.h"
#include "r_glsl.h"

static GLhandleARB s_glslProgram = 0;
static GLint s_modelViewProjectionLocation = -1;
static GLint s_baseTextureLocation = -1;
static GLint s_useBaseTextureLocation = -1;
static GLint s_useVertexColorLocation = -1;
static bool s_glslAvailable = false;

enum
{
	GLSL_ATTR_POSITION = 0,
	GLSL_ATTR_TEXCOORD = 1,
	GLSL_ATTR_COLOR = 2
};

static bool R_GLSL_HasRequiredAPI( void )
{
	if( !GL_Support( R_SHADER_OBJECTS_EXT ) || !GL_Support( R_SHADER_GLSL100_EXT ))
		return false;
	if( !GL_Support( R_VERTEX_SHADER_EXT ) || !GL_Support( R_FRAGMENT_SHADER_EXT ))
		return false;
	if( !pglCreateShaderObjectARB || !pglShaderSourceARB || !pglCompileShaderARB ||
		!pglCreateProgramObjectARB || !pglAttachObjectARB || !pglLinkProgramARB ||
		!pglDeleteObjectARB || !pglGetObjectParameterivARB || !pglGetInfoLogARB ||
		!pglBindAttribLocationARB || !pglGetUniformLocationARB ||
		!pglUseProgramObjectARB || !pglUniformMatrix4fvARB || !pglUniform1iARB )
		return false;
	return true;
}

static bool R_GLSL_CompileStage( GLenum type, const char *source, GLhandleARB *outShader )
{
	GLint compiled = GL_FALSE;
	GLint logLength = 0;
	GLhandleARB shader;

	if( !source || !outShader )
		return false;

	shader = pglCreateShaderObjectARB( type );
	if( !shader )
		return false;

	pglShaderSourceARB( shader, 1, (const GLcharARB **)&source, NULL );
	pglCompileShaderARB( shader );
	pglGetObjectParameterivARB( shader, GL_OBJECT_COMPILE_STATUS_ARB, &compiled );

	if( compiled != GL_TRUE )
	{
		char log[2048];
		GLsizei written = 0;
		pglGetObjectParameterivARB( shader, GL_OBJECT_INFO_LOG_LENGTH_ARB, &logLength );
		if( logLength > 1 )
		{
			pglGetInfoLogARB( shader, sizeof( log ) - 1, &written, log );
			log[written > 0 && written < (GLsizei)sizeof( log ) ? written : sizeof( log ) - 1] = '\0';
			ALERT( at_warning, "GLSL: shader compile failed: %s\n", log );
		}
		else ALERT( at_warning, "GLSL: shader compile failed (no driver log)\n" );
		pglDeleteObjectARB( shader );
		return false;
	}

	*outShader = shader;
	return true;
}

bool R_GLSL_Init( void )
{
#ifdef __ANDROID__
	static const char *vertexSource =
		"precision highp float;\n"
		"attribute vec3 aPosition;\n"
		"attribute vec2 aTexCoord;\n"
		"attribute vec4 aColor;\n"
		"uniform mat4 uModelViewProjectionMatrix;\n"
		"varying vec2 vTexCoord;\n"
		"varying vec4 vColor;\n"
		"void main() {\n"
		"  gl_Position = uModelViewProjectionMatrix * vec4(aPosition, 1.0);\n"
		"  vTexCoord = aTexCoord;\n"
		"  vColor = aColor;\n"
		"}\n";
	static const char *fragmentSource =
		"precision mediump float;\n"
		"uniform sampler2D uBaseTexture;\n"
		"uniform int uUseBaseTexture;\\n\"\n\t\t\"uniform int uUseVertexColor;\n"
		"varying vec2 vTexCoord;\n"
		"varying vec4 vColor;\n"
		"void main() {\n"
		"  vec4 baseColor = vec4(1.0);\n"
		"  if (uUseBaseTexture != 0) baseColor = texture2D(uBaseTexture, vTexCoord);\n"
		"  vec4 vertexColor = vec4(1.0);\\n\"\n\t\t\"  if (uUseVertexColor != 0) vertexColor = vColor;\\n\"\n\t\t\"  gl_FragColor = baseColor * vertexColor;\n"
		"}\n";
#else
	static const char *vertexSource =
		"#version 120\n"
		"attribute vec3 aPosition;\n"
		"attribute vec2 aTexCoord;\n"
		"attribute vec4 aColor;\n"
		"uniform mat4 uModelViewProjectionMatrix;\n"
		"varying vec2 vTexCoord;\n"
		"varying vec4 vColor;\n"
		"void main() {\n"
		"  gl_Position = uModelViewProjectionMatrix * vec4(aPosition, 1.0);\n"
		"  vTexCoord = aTexCoord;\n"
		"  vColor = aColor;\n"
		"}\n";
	static const char *fragmentSource =
		"#version 120\n"
		"uniform sampler2D uBaseTexture;\n"
		"uniform int uUseBaseTexture;\\n\"\n\t\t\"uniform int uUseVertexColor;\n"
		"varying vec2 vTexCoord;\n"
		"varying vec4 vColor;\n"
		"void main() {\n"
		"  vec4 baseColor = vec4(1.0);\n"
		"  if (uUseBaseTexture != 0) baseColor = texture2D(uBaseTexture, vTexCoord);\n"
		"  vec4 vertexColor = vec4(1.0);\\n\"\n\t\t\"  if (uUseVertexColor != 0) vertexColor = vColor;\\n\"\n\t\t\"  gl_FragColor = baseColor * vertexColor;\n"
		"}\n";
#endif

	GLhandleARB vertexShader = 0;
	GLhandleARB fragmentShader = 0;
	GLint linked = GL_FALSE;
	GLint logLength = 0;

	R_GLSL_Shutdown();

	if( !R_GLSL_HasRequiredAPI() )
	{
		ALERT( at_aiconsole, "GLSL: shader-object API unavailable; keeping legacy renderer\n" );
		return false;
	}

	if( !R_GLSL_CompileStage( GL_VERTEX_SHADER_ARB, vertexSource, &vertexShader ))
		return false;

	if( !R_GLSL_CompileStage( GL_FRAGMENT_SHADER_ARB, fragmentSource, &fragmentShader ))
	{
		pglDeleteObjectARB( vertexShader );
		return false;
	}

	s_glslProgram = pglCreateProgramObjectARB();
	if( !s_glslProgram )
	{
		pglDeleteObjectARB( vertexShader );
		pglDeleteObjectARB( fragmentShader );
		return false;
	}

	pglAttachObjectARB( s_glslProgram, vertexShader );
	pglAttachObjectARB( s_glslProgram, fragmentShader );
	pglBindAttribLocationARB( s_glslProgram, GLSL_ATTR_POSITION, "aPosition" );
	pglBindAttribLocationARB( s_glslProgram, GLSL_ATTR_TEXCOORD, "aTexCoord" );
	pglBindAttribLocationARB( s_glslProgram, GLSL_ATTR_COLOR, "aColor" );
	pglLinkProgramARB( s_glslProgram );
	pglGetObjectParameterivARB( s_glslProgram, GL_OBJECT_LINK_STATUS_ARB, &linked );

	pglDeleteObjectARB( vertexShader );
	pglDeleteObjectARB( fragmentShader );

	if( linked != GL_TRUE )
	{
		char log[2048];
		GLsizei written = 0;
		pglGetObjectParameterivARB( s_glslProgram, GL_OBJECT_INFO_LOG_LENGTH_ARB, &logLength );
		if( logLength > 1 )
		{
			pglGetInfoLogARB( s_glslProgram, sizeof( log ) - 1, &written, log );
			log[written > 0 && written < (GLsizei)sizeof( log ) ? written : sizeof( log ) - 1] = '\0';
			ALERT( at_warning, "GLSL: program link failed: %s\n", log );
		}
		else ALERT( at_warning, "GLSL: program link failed (no driver log)\n" );
		pglDeleteObjectARB( s_glslProgram );
		s_glslProgram = 0;
		return false;
	}

	s_modelViewProjectionLocation = pglGetUniformLocationARB( s_glslProgram, "uModelViewProjectionMatrix" );
	s_baseTextureLocation = pglGetUniformLocationARB( s_glslProgram, "uBaseTexture" );
	s_useBaseTextureLocation = pglGetUniformLocationARB( s_glslProgram, "uUseBaseTexture" );
	s_useVertexColorLocation = pglGetUniformLocationARB( s_glslProgram, "uUseVertexColor" );
	if( s_modelViewProjectionLocation < 0 || s_baseTextureLocation < 0 || s_useBaseTextureLocation < 0 || s_useVertexColorLocation < 0 )
	{
		ALERT( at_warning, "GLSL: required Studio uniforms were not found\n" );
		pglDeleteObjectARB( s_glslProgram );
		s_glslProgram = 0;
		return false;
	}

	s_glslAvailable = true;
	ALERT( at_aiconsole, "GLSL: Studio shader program compiled and linked; legacy draw path remains active\n" );
	return true;
}

bool R_GLSL_BindStudio( bool useBaseTexture, bool useVertexColor )
{
	GLfloat matrix[16];

	if( !s_glslAvailable || !s_glslProgram )
		return false;

	// Studio vertex positions are CPU-skinned before submission. RI.modelviewMatrix
	// already contains the current entity transform; do not apply it a second time.
	RI.projectionMatrix.Concat( RI.modelviewMatrix ).CopyToArray( matrix );

	pglUseProgramObjectARB( s_glslProgram );
	pglUniformMatrix4fvARB( s_modelViewProjectionLocation, 1, GL_FALSE, matrix );
	pglUniform1iARB( s_baseTextureLocation, 0 );
	pglUniform1iARB( s_useBaseTextureLocation, useBaseTexture ? 1 : 0 );
	pglUniform1iARB( s_useVertexColorLocation, useVertexColor ? 1 : 0 );
	return true;
}

void R_GLSL_UnbindStudio( void )
{
	if( pglUseProgramObjectARB )
		pglUseProgramObjectARB( 0 );
}

void R_GLSL_Shutdown( void )
{
	if( s_glslProgram && pglDeleteObjectARB )
		pglDeleteObjectARB( s_glslProgram );
	s_glslProgram = 0;
	s_modelViewProjectionLocation = -1;
	s_baseTextureLocation = -1;
	s_useBaseTextureLocation = -1;
	s_useVertexColorLocation = -1;
	s_glslAvailable = false;
}

bool R_GLSL_IsAvailable( void )
{
	return s_glslAvailable;
}
