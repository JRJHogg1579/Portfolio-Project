#version 420 core

in vec3 Vnormal;
in vec3 Vpos;
out vec4 FragColour;

uniform mat4 modelMatrix;
uniform vec3 sunPos;

void main()
{
	vec4 colour = vec4(0.5,0.5,1,1);

	vec3 lightDir = vec3(normalize(vec3(Vpos.x, Vpos.y, Vpos.z) - sunPos));

	vec3 normal;
	normal = mat3(transpose(inverse(modelMatrix))) * Vnormal;
	float intensity = max(dot(normal, -lightDir), 0.1f);

	colour = vec4(colour.xyz * intensity, 1);

	FragColour = colour;
}