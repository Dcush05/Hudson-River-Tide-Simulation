#version 300 es
precision highp float;

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec4 aColor;
layout (location = 3) in vec2 aTexCoords;
layout (location = 4) in uint aIsWater;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform bool uHasForecast;
uniform float uTide[65];
uniform float uCrest;

out vec4 vColor;
out vec3 vNormal;
out vec3 vWorldPos;

void main()
{
    vNormal = aNormal;
    vColor = aColor;
    vec3 position = aPos;

    if (aIsWater > 0u)
    {
        float upriver = aTexCoords.y;
        float sampleIndex = clamp(upriver, 0.0, 1.0) * 64.0;
        int lower = int(sampleIndex);
        float metres = mix(uTide[lower], uTide[min(lower + 1, 64)], fract(sampleIndex));
        // Map station-local MLLW heights onto the schematic terrain grid.
        position.y += (metres - 0.65) * 0.35;
        if (uCrest >= 0.0)
        {
            float marker = 1.0 - smoothstep(0.0, 0.035, abs(upriver - uCrest));
            vColor = mix(vColor, vec4(0.65, 0.95, 1.0, 1.0), marker);
        }
        if (!uHasForecast)
            position.y = -1000.0;
    }

    vec4 worldPos = model * vec4(position, 1.0);
    vWorldPos = worldPos.xyz;
    gl_Position = projection * worldPos;
}
