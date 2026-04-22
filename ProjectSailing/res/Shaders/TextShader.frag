#version 420 core

in vec2 tC;
layout (binding = 1) uniform sampler2D diffuse;

uniform bool clicked;
uniform bool highlighted;

out vec4 FragColour;

void main()
{
	vec4 colour = texture2D(diffuse, tC);

	if(clicked && texture2D(diffuse, tC) != vec4(0,0,0,1))
	{
		colour = vec4(0,0,1,1);
	}
	else if(highlighted)
	{
		colour.xyz += 0.2f;
	}

	 FragColour = colour;
}