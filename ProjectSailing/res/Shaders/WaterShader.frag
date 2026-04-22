#version 420 core

layout (binding = 6) uniform samplerCube nightTex;

uniform vec3 sunPos;
uniform float amp;
uniform vec3 camPos;

in vec2 tC;
in vec3 normal;
in vec3 vPos;

out vec4 FragColour;

vec4 GetReflectedColour()
{
	vec3 camToPos = normalize(camPos - vPos);
	vec3 reflectedVector = reflect(camToPos,normalize(normal));	
	vec4 colour = vec4(texture(nightTex, -reflectedVector).rgb, 1.0);

	return colour;
}

void main()
{
	vec4 darkBlue = vec4(0,0,0.8,1);

	vec4 lightBlue = vec4(0,0,1,1);

	vec3 lightDir = normalize(sunPos - vPos);
	
	vec4 colour = mix(darkBlue, lightBlue, pow(dot(normal, lightDir), 2));

	
	float nYPos;

	if(vPos.y < 0)
	{
		nYPos = -vPos.y;
	}
	else 
	{
		nYPos = vPos.y;
	}

	colour = mix(colour,vec4(1,1,1,1), pow((nYPos / amp), 12));

	if(sunPos.y < 0)
	{
		colour = mix(colour, GetReflectedColour(), -sunPos.y / 800);
	}

	FragColour = colour;
}