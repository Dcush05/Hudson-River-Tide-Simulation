#version 300 es
precision highp float;

layout (location = 0) in vec3 aPos;
layout (location = 2) in vec4 aColor;

layout (location = 3) in vec2 aTexCoords;
layout (location = 4) in vec3 aSize;
uniform mat4 projection;

out vec4 vColor;
out vec3 vSize;
out vec2 vTexCoords;

void main()
{
	
	vColor = aColor;
	vSize = aSize;
	vTexCoords = aTexCoords;
	gl_Position = projection * vec4(aPos, 1.0);
}
