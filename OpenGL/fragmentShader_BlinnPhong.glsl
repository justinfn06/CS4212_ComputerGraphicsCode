#version 330 core

layout(location=0) out vec4 fragmentColor;

uniform vec3 diffuseComponent;
uniform vec3 specularComponent;
uniform float phongExponent;
in vec3 viewDirWorld;
in vec4 normal;
in vec4 lightDir;
uniform sampler2D diffuseMap;
uniform bool useDiffuseMap;
in vec2 texCoord;

void main(void)
{

    vec3 N = normalize(normal.xyz);
    vec3 L = normalize(lightDir.xyz);
    vec3 V = normalize(viewDirWorld);

    float diffuseVal = max(0.0, dot(N, L));

    float specularVal = 0.0;

    if (diffuseVal > 0.0)
    {

        vec3 H = normalize(L + V);
        specularVal = pow(
            max(0.0, dot(N, H)),
            phongExponent
        );
    }

    vec3 kd = diffuseComponent;
    if (useDiffuseMap) {
        kd = texture(diffuseMap, texCoord).rgb;
    }
    vec3 diffuseShading = kd * diffuseVal;
    vec3 specularShading = specularComponent * specularVal;

    fragmentColor = vec4(
        diffuseShading + specularShading,
        1.0
    );
}