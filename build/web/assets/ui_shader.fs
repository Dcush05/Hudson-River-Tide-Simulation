#version 300 es
precision mediump float;

in vec4 vColor;
in vec3 vSize;
in vec2 vTexCoords;
out vec4 FragColor;

void main()
{
	vec2 half_size = vSize.xy * 0.5;
	vec2 p = (vTexCoords - vec2(0.5)) * vSize.xy;
	const float radius = 9.5f;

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
