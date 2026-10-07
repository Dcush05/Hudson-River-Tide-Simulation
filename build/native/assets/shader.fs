#version 300 es
precision mediump float;

in vec4 vColor;
in vec3 vNormal;
in vec3 vWorldPos;

out vec4 fragColor;

void main()
{
	fragColor = vColor;
}



