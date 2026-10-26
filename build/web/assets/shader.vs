#version 300 es
precision highp float;

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec4 aColor;
layout (location = 4) in uint aIsWater; 

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float uTime;
uniform float uCurrentTide; // Target maximum height

out vec4 vColor;
out vec3 vNormal;
out vec3 vWorldPos;

void main()
{
    vNormal = aNormal;
    vColor = aColor;

    vec3 modifiedPos = aPos;

    if (aIsWater > 0u) 
    {
        // Max depth below uCurrentTide that the water drops to (e.g. 0.3 units)
        float tideRange = 0.20; 

        // 1. Cohesive tide heave: 
        // 0.0 at peak (uCurrentTide), 1.0 at lowest tide
        // Scales all vertices together so the whole body of water breathes
        float tideCycle = 0.5 * (1.0 - cos(uTime * 0.3));

        // 2. Smooth directional river ripples (no noise/hash!):
        // Low spatial frequencies (e.g. 0.5 to 1.0) prevent visual pinching/static
        float wave1 = sin(uTime * 2.0 + aPos.x * 0.4 + aPos.z * 0.6);
        float wave2 = cos(uTime * 1.5 - aPos.x * 0.3 + aPos.z * 0.5);
        
        // Ripple ripple factor strictly within [0.0, 1.0]
        float surfaceRipples = 0.5 * (1.0 - (wave1 * 0.6 + wave2 * 0.4));

        // Combine: main tidal dip + subtle surface undulations
        float totalDip = (tideCycle * 0.75 + surfaceRipples * 0.25) * tideRange;

        // Guaranteed: Never exceeds uCurrentTide, smoothly dips downwards
        modifiedPos.y = uCurrentTide - totalDip;
    }

    vec4 worldPos = model * vec4(modifiedPos, 1.0);
    vWorldPos = worldPos.xyz;
    gl_Position = projection * worldPos;
}
