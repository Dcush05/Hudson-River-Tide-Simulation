#version 300 es

precision mediump float;
in vec2 TexCoords;
out vec4 color;
uniform sampler2D text;
uniform vec4 textColor;

void main()
{    
    float alpha = texture(text, vec2(TexCoords.x, 1.0 - TexCoords.y)).r;
    color = vec4(textColor.rgb, alpha);
}  
