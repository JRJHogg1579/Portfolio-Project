#version 420 core

in vec2 tC;
layout (binding = 0) uniform sampler2D wood;
layout (binding = 1) uniform sampler2D string;

out vec4 FragColour;

void main()
{
	vec4 colour;
	if(tC.x > 0.70)
	{
		colour = texture2D(string, tC);
	}
	else
	{	
		colour = texture2D(wood, tC);
	}

	 FragColour = colour;
}