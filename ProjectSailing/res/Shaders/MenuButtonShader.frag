#version 400

in vec2 tC;
uniform sampler2D diffuse;

uniform bool highlighted;
uniform bool clicked;

out vec4 FragColour;

void main()
{
	vec4 colour = texture2D(diffuse, tC);;

	if(clicked)
	{
		colour = vec4(0,0,1,1);
	}
	else if(highlighted)
	{
		colour.xyz += 0.2f;
	}

	 FragColour = colour;
}