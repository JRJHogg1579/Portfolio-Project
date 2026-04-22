#version 420 core

in vec2 tC;
layout (binding = 0) uniform sampler2D diffuse;

out vec4 FragColour;

void main()
{
	 FragColour = texture2D(diffuse, tC);
}