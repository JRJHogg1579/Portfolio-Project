#version 420 core

layout (binding = 9) uniform sampler2D screenTexture;

in vec2 TexCoords;

out vec4 FragColor;


void main()
{ 
	FragColor = texture(screenTexture, TexCoords);
}