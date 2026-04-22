#version 420 core

layout (binding = 0) uniform sampler2D wood;
layout (binding = 1) uniform sampler2D cloth;

in vec2 tC;
in vec3 Vnormal;
in vec3 Vpos;

out vec4 FragColour;
uniform bool mast;
uniform bool anchored;
uniform mat4 modelMatrix;
uniform vec3 sunPos;

void main()
{
	vec3 lightDir = vec3(normalize(vec3(Vpos.x, Vpos.y, Vpos.z) - sunPos));

	vec3 normal;
	normal = mat3(transpose(inverse(modelMatrix))) * Vnormal;
	float intensity = max(dot(normal, -lightDir), 0.1f);

	vec4 colour;

	// If the boat is the mast, then check the uv, if it is the sail then use the fabric texture
	// make it transparent if the boat is anchored, otherwise if it is anywhere else, use 
	// the wood texture
	if(tC.x > 0.75 && mast && !anchored)
	{
		colour = texture2D(cloth, tC);
	}
	else if(tC.x > 0.75 && mast && anchored)
	{
		colour = glm::vec4(0,0,0,0);
	}
	else
	{
		colour = texture2D(wood, tC);
	}

	if(sunPos.y > 0)
	{
		colour = vec4(colour.rgb * intensity, colour.a);
	}
	else
	{
		colour = vec4(colour.rgb * 0.1, colour.a);
	}

	FragColour = colour;
}