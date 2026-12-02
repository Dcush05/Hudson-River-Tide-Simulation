#version 300 es
precision highp float;

in vec4 vColor;
in vec3 vViewNormal;
in vec3 vViewPos;

uniform mat4 view;
out vec4 FragColor;

void main()
{
    vec3 N = normalize(vViewNormal);
    vec3 V = normalize(-vViewPos);

    if (dot(N, V) < 0.0)
    {
        N = -N;
    }

    vec3 worldLightDir = normalize(vec3(-0.5, 0.8, 0.6));
    vec3 L = normalize(mat3(view) * worldLightDir);

    float ndotl = max(dot(N, L), 0.0);

    float ambientStrength = 0.45; // Lifts dark/back faces so details stay readable
    float diffuseStrength = 0.85; // Controls directional shading strength
    float exposure = 1.25;        // Overall brightness multiplier

    float lighting = (ambientStrength + ndotl * diffuseStrength) * exposure;
    vec3 litColor = vColor.rgb * lighting;

    FragColor = vec4(litColor, vColor.a);
}
