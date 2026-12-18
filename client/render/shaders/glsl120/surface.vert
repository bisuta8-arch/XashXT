#version 120

varying vec2 vTexCoord;
varying vec3 vNormalView;

void main()
{
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
    vTexCoord = gl_MultiTexCoord0.st;
    vNormalView = normalize(gl_NormalMatrix * gl_Normal);
}
