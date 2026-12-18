/*
 * r_glsl.cpp - optional GLSL program lifecycle.
 *
 * This first integration stage uses the renderer's already-loaded ARB shader
 * object entry points. It creates and links a tiny compatibility-profile
 * program as a capability/lifecycle smoke test, but does not bind it for
 * drawing. The existing renderer remains responsible for all rendering.
 */
#include "hud.h"
#include "r_local.h"
#include "r_glsl.h"

static GLhandleARB s_glslProgram = 0;
static bool s_glslAvailable = false;

static bool R_GLSL_HasRequiredAPI( void )
{
	if( !GL_Support( R_SHADER_OBJECTS_EXT ) || !GL_Support( R_SHADER_GLSL100_EXT ))
		return false;
	if( !GL_Support( R_VERTEX_SHADER_EXT ) || !GL_Support( R_FRAGMENT_SHADER_EXT ))
		return false;
	if( !pglCreateShaderObjectARB || !pglShaderSourceARB || !pglCompileShaderARB ||
		!pglCreateProgramObjectARB || !pglAttachObjectARB || !pglLinkProgramARB ||
		!pglDeleteObjectARB || !pglGetObjectParameterivARB || !pglGetInfoLogARB )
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
	// GLES 2.0 requires explicit vertex attributes and fragment precision.
	static const char *vertexSource =
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTexCoord;\n"
		"uniform mat4 uModelViewProjection;\n"
		"varying vec2 vTexCoord;\n"
		"void main() {\n"
		"  gl_Position = uModelViewProjection * aPosition;\n"
		"  vTexCoord = aTexCoord;\n"
		"}\n";
	static const char *fragmentSource =
		"precision mediump float;\n"
		"uniform sampler2D uBaseTexture;\n"
		"varying vec2 vTexCoord;\n"
		"void main() { gl_FragColor = texture2D(uBaseTexture, vTexCoord); }\n";
#else
	// Desktop compatibility-profile GLSL 1.10 smoke test.
	static const char *vertexSource =
		"varying vec2 vTexCoord;\n"
		"void main() {\n"
		"  gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;\n"
		"  vTexCoord = gl_MultiTexCoord0.st;\n"
		"}\n";
	static const char *fragmentSource =
		"uniform sampler2D uBaseTexture;\n"
		"varying vec2 vTexCoord;\n"
		"void main() { gl_FragColor = texture2D(uBaseTexture, vTexCoord); }\n";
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

	s_glslAvailable = true;
	ALERT( at_aiconsole, "GLSL: compatibility shader program compiled and linked; legacy renderer unchanged\n" );
	return true;
}

void R_GLSL_Shutdown( void )
{
	if( s_glslProgram && pglDeleteObjectARB )
		pglDeleteObjectARB( s_glslProgram );
	s_glslProgram = 0;
	s_glslAvailable = false;
}

bool R_GLSL_IsAvailable( void )
{
	return s_glslAvailable;
}
