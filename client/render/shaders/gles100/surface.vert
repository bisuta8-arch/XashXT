#version 100

attribute vec4 aPosition;
attribute vec3 aNormal;
attribute vec2 aTexCoord;

uniform mat4 uModelViewProjectionMatrix;
uniform mat3 uNormalMatrix;

varying vec2 vTexCoord;
varying vec3 vNormalView;

void main()
{
    gl_Position = uModelViewProjectionMatrix * aPosition;
    vTexCoord = aTexCoord;
    vNormalView = normalize(uNormalMatrix * aNormal);
}
