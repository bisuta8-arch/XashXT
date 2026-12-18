#version 100

precision mediump float;

uniform sampler2D uBaseTexture;
uniform vec3 uLightDirectionView;
uniform vec3 uAmbientColor;
uniform vec3 uDiffuseColor;
uniform float uOpacity;

varying vec2 vTexCoord;
varying vec3 vNormalView;

void main()
{
    vec4 base = texture2D(uBaseTexture, vTexCoord);
    vec3 normal = normalize(vNormalView);
    vec3 lightDir = normalize(uLightDirectionView);
    float diffuse = max(dot(normal, lightDir), 0.0);
    vec3 lighting = uAmbientColor + uDiffuseColor * diffuse;

    gl_FragColor = vec4(base.rgb * lighting, base.a * uOpacity);
}
