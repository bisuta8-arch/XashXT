#version 120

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
    vec3 n = normalize(vNormalView);
    vec3 l = normalize(uLightDirectionView);
    float ndotl = max(dot(n, l), 0.0);
    vec3 lighting = uAmbientColor + uDiffuseColor * ndotl;

    gl_FragColor = vec4(base.rgb * lighting, base.a * uOpacity);
}
