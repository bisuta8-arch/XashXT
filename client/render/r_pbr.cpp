/*
 * r_pbr.cpp - Physically based rendering GLSL program bootstrap
 * Copyright (C) 2026
 *
 * This file is part of XashXT and is distributed under the GNU GPL v3 or later.
 */
#ifdef _WIN32
/*
 * The Windows SDK may declare its own HSPRITE handle. Rename that SDK
 * identifier while Windows headers are parsed; XashXT's client API uses
 * HSPRITE as an integer handle in cdll_int.h.
 */
#ifndef NOGDI
#define NOGDI
#endif
#define HSPRITE HSPRITE_GDI
#include <windows.h>
#undef HSPRITE
#endif

#include "hud.h"
#include "utils.h"
#include "r_local.h"
#include "r_pbr.h"

#define GL_VERTEX_SHADER_ARB             0x8B31
#define GL_FRAGMENT_SHADER_ARB           0x8B30
#define GL_OBJECT_COMPILE_STATUS_ARB     0x8B81
#define GL_OBJECT_LINK_STATUS_ARB        0x8B82
#define GL_OBJECT_INFO_LOG_LENGTH_ARB    0x8B84

static GLhandleARB g_pbrProgram = 0;
static cvar_t *r_pbr = NULL;
static GLint uAlbedoLocation = -1, uLightmapLocation = -1;
static GLint uMRLocation = -1, uAOLocation = -1, uEmissiveLocation = -1;
static GLint uUseLightmapLocation = -1;
static GLint uLightDirectionLocation = -1, uLightColorLocation = -1;
static GLint uAmbientColorLocation = -1, uMetallicLocation = -1, uRoughnessLocation = -1;
static GLint uUseMRLocation = -1, uUseAOLocation = -1, uUseEmissiveLocation = -1;

/*
 * Compatibility-profile GLSL 1.20 is intentional: XashXT's renderer uses
 * the fixed-function vertex inputs and must continue to run on legacy GL.
 */
static const char *pbrVertexShader =
"#version 120\n"
"varying vec3 vViewPosition;\n"
"varying vec3 vViewNormal;\n"
"varying vec2 vTexCoord;\n"
"varying vec2 vLightmapCoord;\n"
"void main()\n"
"{\n"
"    vec4 viewPosition = gl_ModelViewMatrix * gl_Vertex;\n"
"    vViewPosition = viewPosition.xyz;\n"
"    vViewNormal = normalize(gl_NormalMatrix * gl_Normal);\n"
"    vTexCoord = gl_MultiTexCoord0.st;\n"
"    vLightmapCoord = gl_MultiTexCoord1.st;\n"
"    gl_FrontColor = gl_Color;\n"
"    gl_Position = gl_ProjectionMatrix * viewPosition;\n"
"}\n";

static const char *pbrFragmentShader =
"#version 120\n"
"varying vec3 vViewPosition;\n"
"varying vec3 vViewNormal;\n"
"varying vec2 vTexCoord;\n"
"varying vec2 vLightmapCoord;\n"
"uniform sampler2D uAlbedoMap;\n"
"uniform sampler2D uLightmapMap;\n"
"uniform float uUseLightmapMap;\n"
"uniform sampler2D uMetallicRoughnessMap;\n"
"uniform sampler2D uAOMap;\n"
"uniform sampler2D uEmissiveMap;\n"
"uniform vec3 uLightDirection;\n"
"uniform vec3 uLightColor;\n"
"uniform vec3 uAmbientColor;\n"
"uniform float uMetallic;\n"
"uniform float uRoughness;\n"
"uniform float uUseMetallicRoughnessMap;\n"
"uniform float uUseAOMap;\n"
"uniform float uUseEmissiveMap;\n"
"const float PI = 3.14159265359;\n"
"float DistributionGGX(vec3 N, vec3 H, float roughness)\n"
"{\n"
"    float a = roughness * roughness;\n"
"    float a2 = a * a;\n"
"    float NdotH = max(dot(N, H), 0.0);\n"
"    float d = NdotH * NdotH * (a2 - 1.0) + 1.0;\n"
"    return a2 / max(PI * d * d, 0.000001);\n"
"}\n"
"float GeometrySchlickGGX(float NdotV, float roughness)\n"
"{\n"
"    float r = roughness + 1.0;\n"
"    float k = (r * r) / 8.0;\n"
"    return NdotV / max(NdotV * (1.0 - k) + k, 0.000001);\n"
"}\n"
"float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)\n"
"{\n"
"    return GeometrySchlickGGX(max(dot(N,V),0.0),roughness) * GeometrySchlickGGX(max(dot(N,L),0.0),roughness);\n"
"}\n"
"vec3 FresnelSchlick(float cosTheta, vec3 F0)\n"
"{\n"
"    return F0 + (1.0 - F0) * pow(1.0 - clamp(cosTheta,0.0,1.0), 5.0);\n"
"}\n"
"void main()\n"
"{\n"
"    vec4 albedoSample = texture2D(uAlbedoMap, vTexCoord) * gl_Color;\n"
"    vec3 albedo = pow(max(albedoSample.rgb, vec3(0.0)), vec3(2.2));\n"
"    vec4 mr = texture2D(uMetallicRoughnessMap, vTexCoord);\n"
"    float metallic = mix(clamp(uMetallic,0.0,1.0), mr.b, clamp(uUseMetallicRoughnessMap,0.0,1.0));\n"
"    float roughness = mix(clamp(uRoughness,0.04,1.0), mr.g, clamp(uUseMetallicRoughnessMap,0.0,1.0));\n"
"    roughness = clamp(roughness, 0.04, 1.0);\n"
"    float ao = mix(1.0, texture2D(uAOMap,vTexCoord).r, clamp(uUseAOMap,0.0,1.0));\n"
"    vec3 N = normalize(vViewNormal);\n"
"    vec3 V = normalize(-vViewPosition);\n"
"    vec3 L = normalize(uLightDirection);\n"
"    vec3 H = normalize(V + L);\n"
"    vec3 F0 = mix(vec3(0.04), albedo, metallic);\n"
"    vec3 F = FresnelSchlick(max(dot(H,V),0.0),F0);\n"
"    float NDF = DistributionGGX(N,H,roughness);\n"
"    float G = GeometrySmith(N,V,L,roughness);\n"
"    vec3 specular = (NDF * G * F) / max(4.0 * max(dot(N,V),0.0) * max(dot(N,L),0.0),0.001);\n"
"    vec3 kS = F;\n"
"    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);\n"
"    float NdotL = max(dot(N,L),0.0);\n"
"    vec3 direct = (kD * albedo / PI + specular) * uLightColor * NdotL;\n"
"    vec3 bakedLighting = mix(uAmbientColor, pow(max(texture2D(uLightmapMap,vLightmapCoord).rgb,vec3(0.0)),vec3(2.2)), clamp(uUseLightmapMap,0.0,1.0));\n"
"    vec3 ambient = bakedLighting * albedo * ao;\n"
"    vec3 emissive = texture2D(uEmissiveMap,vTexCoord).rgb * clamp(uUseEmissiveMap,0.0,1.0);\n"
"    vec3 color = ambient + direct + emissive;\n"
"    color = color / (color + vec3(1.0));\n"
"    color = pow(max(color,vec3(0.0)),vec3(1.0/2.2));\n"
"    gl_FragColor = vec4(color, albedoSample.a);\n"
"}\n";

static bool R_PBR_CompileShader( GLenum type, const char *source, GLhandleARB *shader )
{
    GLint compiled = 0;
    GLint logLength = 0;
    GLcharARB logText[2048];

    *shader = pglCreateShaderObjectARB( type );
    if( !*shader )
        return false;

    pglShaderSourceARB( *shader, 1, (const GLcharARB **)&source, NULL );
    pglCompileShaderARB( *shader );
    pglGetObjectParameterivARB( *shader, GL_OBJECT_COMPILE_STATUS_ARB, &compiled );

    if( !compiled )
    {
        pglGetObjectParameterivARB( *shader, GL_OBJECT_INFO_LOG_LENGTH_ARB, &logLength );
        if( logLength > 1 )
        {
            GLsizei written = 0;
            pglGetInfoLogARB( *shader, sizeof( logText ), &written, logText );
            logText[sizeof( logText ) - 1] = 0;
            ALERT( at_warning, "PBR GLSL compile failed: %s\n", logText );
        }
        pglDeleteObjectARB( *shader );
        *shader = 0;
        return false;
    }

    return true;
}

bool R_PBR_Init( void )
{
    GLhandleARB vertexShader = 0;
    GLhandleARB fragmentShader = 0;
    GLint linked = 0;

    R_PBR_Shutdown();
    if( !r_pbr ) r_pbr = CVAR_REGISTER( "r_pbr", "0", FCVAR_ARCHIVE );

    GLint maxTextureUnits = 0;

    if( !GL_Support( R_SHADER_OBJECTS_EXT ) ||
        !GL_Support( R_SHADER_GLSL100_EXT ) ||
        !GL_Support( R_VERTEX_SHADER_EXT ) ||
        !GL_Support( R_FRAGMENT_SHADER_EXT ) )
    {
        ALERT( at_console, "PBR: GLSL 1.00 shader support is unavailable; using classic renderer.\n" );
        return false;
    }

    // Albedo, lightmap, metallic/roughness, AO and emissive use units 0..4.
    pglGetIntegerv( GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS_ARB, &maxTextureUnits );
    if( maxTextureUnits < 5 )
    {
        ALERT( at_console, "PBR: at least five texture units are required; using classic renderer.\n" );
        return false;
    }

    if( !R_PBR_CompileShader( GL_VERTEX_SHADER_ARB, pbrVertexShader, &vertexShader ) )
        return false;
    if( !R_PBR_CompileShader( GL_FRAGMENT_SHADER_ARB, pbrFragmentShader, &fragmentShader ) )
    {
        pglDeleteObjectARB( vertexShader );
        return false;
    }

    g_pbrProgram = pglCreateProgramObjectARB();
    if( !g_pbrProgram )
    {
        pglDeleteObjectARB( vertexShader );
        pglDeleteObjectARB( fragmentShader );
        return false;
    }

    pglAttachObjectARB( g_pbrProgram, vertexShader );
    pglAttachObjectARB( g_pbrProgram, fragmentShader );
    pglLinkProgramARB( g_pbrProgram );
    pglGetObjectParameterivARB( g_pbrProgram, GL_OBJECT_LINK_STATUS_ARB, &linked );

    pglDeleteObjectARB( vertexShader );
    pglDeleteObjectARB( fragmentShader );

    if( !linked )
    {
        GLcharARB logText[2048];
        GLsizei written = 0;
        pglGetInfoLogARB( g_pbrProgram, sizeof( logText ), &written, logText );
        logText[sizeof( logText ) - 1] = 0;
        ALERT( at_warning, "PBR GLSL link failed: %s\n", logText );
        R_PBR_Shutdown();
        return false;
    }

    uAlbedoLocation = pglGetUniformLocationARB( g_pbrProgram, "uAlbedoMap" );
    uLightmapLocation = pglGetUniformLocationARB( g_pbrProgram, "uLightmapMap" );
    uMRLocation = pglGetUniformLocationARB( g_pbrProgram, "uMetallicRoughnessMap" );
    uAOLocation = pglGetUniformLocationARB( g_pbrProgram, "uAOMap" );
    uEmissiveLocation = pglGetUniformLocationARB( g_pbrProgram, "uEmissiveMap" );
    uUseLightmapLocation = pglGetUniformLocationARB( g_pbrProgram, "uUseLightmapMap" );
    uLightDirectionLocation = pglGetUniformLocationARB( g_pbrProgram, "uLightDirection" );
    uLightColorLocation = pglGetUniformLocationARB( g_pbrProgram, "uLightColor" );
    uAmbientColorLocation = pglGetUniformLocationARB( g_pbrProgram, "uAmbientColor" );
    uMetallicLocation = pglGetUniformLocationARB( g_pbrProgram, "uMetallic" );
    uRoughnessLocation = pglGetUniformLocationARB( g_pbrProgram, "uRoughness" );
    uUseMRLocation = pglGetUniformLocationARB( g_pbrProgram, "uUseMetallicRoughnessMap" );
    uUseAOLocation = pglGetUniformLocationARB( g_pbrProgram, "uUseAOMap" );
    uUseEmissiveLocation = pglGetUniformLocationARB( g_pbrProgram, "uUseEmissiveMap" );

    ALERT( at_console, "PBR: GLSL 1.20 material program compiled successfully.\n" );
    return true;
}

void R_PBR_Shutdown( void )
{
    if( g_pbrProgram )
    {
        pglUseProgramObjectARB( 0 );
        pglDeleteObjectARB( g_pbrProgram );
        g_pbrProgram = 0;
    }
}

bool R_PBR_Available( void )
{
    return g_pbrProgram != 0;
}

bool R_PBR_Enabled( void )
{
    return g_pbrProgram != 0 && r_pbr && r_pbr->value != 0.0f;
}

void R_PBR_Bind( bool useLightmap )
{
    if( !g_pbrProgram )
        return;

    pglUseProgramObjectARB( g_pbrProgram );
    if( uAlbedoLocation >= 0 ) pglUniform1iARB( uAlbedoLocation, 0 );
    if( uLightmapLocation >= 0 ) pglUniform1iARB( uLightmapLocation, 1 );
    if( uMRLocation >= 0 ) pglUniform1iARB( uMRLocation, 2 );
    if( uAOLocation >= 0 ) pglUniform1iARB( uAOLocation, 3 );
    if( uEmissiveLocation >= 0 ) pglUniform1iARB( uEmissiveLocation, 4 );
    if( uUseLightmapLocation >= 0 ) pglUniform1fARB( uUseLightmapLocation, useLightmap ? 1.0f : 0.0f );
    if( uLightDirectionLocation >= 0 )
    {
        // The shader evaluates lighting in view space; keep the sun direction fixed in world space.
        const Vector lightDirection( 0.35f, 0.55f, 0.76f );
        pglUniform3fARB( uLightDirectionLocation,
            DotProduct( lightDirection, RI.vright ),
            DotProduct( lightDirection, RI.vup ),
            -DotProduct( lightDirection, RI.vforward ) );
    }
    if( uLightColorLocation >= 0 ) pglUniform3fARB( uLightColorLocation, 0.75f, 0.75f, 0.75f );
    if( uAmbientColorLocation >= 0 ) pglUniform3fARB( uAmbientColorLocation, 0.18f, 0.18f, 0.18f );
    if( uMetallicLocation >= 0 ) pglUniform1fARB( uMetallicLocation, 0.0f );
    if( uRoughnessLocation >= 0 ) pglUniform1fARB( uRoughnessLocation, 0.8f );
    if( uUseMRLocation >= 0 ) pglUniform1fARB( uUseMRLocation, 0.0f );
    if( uUseAOLocation >= 0 ) pglUniform1fARB( uUseAOLocation, 0.0f );
    if( uUseEmissiveLocation >= 0 ) pglUniform1fARB( uUseEmissiveLocation, 0.0f );
}

void R_PBR_Unbind( void )
{
    if( GL_Support( R_SHADER_OBJECTS_EXT ) )
        pglUseProgramObjectARB( 0 );
}
