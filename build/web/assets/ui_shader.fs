#version 300 es
precision mediump float;
precision highp int;

flat in uint vFlags;
in vec4 vColor;
in vec3 vSize;
in vec2 vTexCoords;


in float vRadius;
out vec4 FragColor;

uniform int is_texture;
uniform sampler2D u_texture;

float circleShape(float radius, vec2 uv)
{
	float dist = distance(uv, vec2(0.5));
    return 1.0 - smoothstep(radius - 0.01, radius, dist);
}


void main()
{
	uint IS_CIRCLE = 1u << 1u;
	bool is_circle = (vFlags & IS_CIRCLE) != 0u;
	if(is_texture == 0)
	{

		if(is_circle)
		{
			float alpha = circleShape(vRadius, vTexCoords);
			if (alpha <= 0.0)
			{
				discard;
			}
			FragColor = vec4(vColor.rgb, vColor.a * alpha);
		   // FragColor = vec4(1.0, 0.0, 1.0, 1.0); // Bright magenta


		}else{
			vec2 half_size = vSize.xy * 0.5;
			vec2 p = (vTexCoords - vec2(0.5)) * vSize.xy;
			const float radius = 9.5;

			vec2 d = abs(p) - half_size + vec2(radius);
			float rounded = length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - radius;
			//float rounded = 0.0;
			float alpha = 1.0 - smoothstep(-1.0, 0.0, rounded);
			if(alpha <= 0.0)
			{
				discard;
			}


			FragColor = vec4(vColor.rgb, vColor.a * alpha);

		}
	}else if(is_texture == 1){

		FragColor = vColor * texture(u_texture, vTexCoords);

	}

	//FragColor = vec4(1.0, 0.0, 1.0, 1.0); // Bright magenta

}
