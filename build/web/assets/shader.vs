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

uniform float uTime;
uniform float uCurrentTide; // Target maximum height
uniform float uMaxWaterY;
uniform int is3D;


uniform float uWaterFloorY;
uniform float uWaterCeilY;
uniform float uMinTide;
uniform float uMaxTide;


uniform float uSurfaceLowY;
uniform float uSurfaceHighY;
uniform float uDisplayTide;


out vec2 vTexCoords;
out vec4 vColor;
out vec3 vViewNormal;
out vec3 vViewPos;
flat out int vIs3D;
flat out uint vIsWater;

void main()
{
    vColor = aColor;
	vIs3D = is3D;
    vec3 modifiedPos = aPos;
	vTexCoords = aTexCoords;
	vIsWater = aIsWater;
	if(is3D > 0)
	{
		if (aIsWater > 0u)
		{
			float effectiveTide = min(uCurrentTide, uMaxWaterY);

			float tideRange = 0.20;
			float tideCycle = 0.5 * (1.0 - cos(uTime * 0.3));
			float wave1 = sin(uTime * 2.0 + aPos.x * 0.4 + aPos.z * 0.6);
			float wave2 = cos(uTime * 1.5 - aPos.x * 0.3 + aPos.z * 0.5);
			float surfaceRipples = 0.5 * (1.0 - (wave1 * 0.6 + wave2 * 0.4));
			float totalDip = (tideCycle * 0.75 + surfaceRipples * 0.25) * tideRange;

			float topSurfaceY = min(effectiveTide - totalDip, uMaxWaterY);

			if (aNormal.y > 0.5)
			{
				modifiedPos.y = topSurfaceY;
			}
			else if (aNormal.y < -0.5)
			{
				// Keep bottom face pinned to its baked base Y
				modifiedPos.y = aPos.y;
			}
			else
			{
				// Keep side walls stitched to topSurfaceY near the top, and anchored below
				float topEdgeThreshold = effectiveTide - tideRange - 0.01;
				if (aPos.y >= topEdgeThreshold)
				{
					modifiedPos.y = topSurfaceY;
				}
				else
				{
					modifiedPos.y = min(aPos.y, topSurfaceY);
				}
			}
		}

		mat4 modelView = view * model;
		vec4 viewPos = modelView * vec4(modifiedPos, 1.0);

		vViewPos = viewPos.xyz;
		vViewNormal = mat3(modelView) * aNormal;

		gl_Position = projection * viewPos;
	}else{
		vec3 pos2d = aPos;

		if (aIsWater > 0u && aTexCoords.y < 0.5)
		{
			float t = clamp((uDisplayTide - uMinTide) / max(uMaxTide - uMinTide, 1e-4), 0.0, 1.0);
			float surface = mix(uSurfaceLowY, uSurfaceHighY, t);

			float wave =
				  sin(aPos.x * 0.020 + uTime * 1.2) * 2.5
				+ sin(aPos.x * 0.007 - uTime * 0.7) * 1.5;

			pos2d.y = surface + wave;
		}

		gl_Position = projection * vec4(pos2d, 1.0);

   	}

    
}
