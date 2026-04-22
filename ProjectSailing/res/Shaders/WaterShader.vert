#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec2 TextCoords;

out vec2 tC;//name must be different
out vec3 normal;
out vec3 vPos;

uniform mat4 transform;
uniform float counter;
uniform vec3 offset;
uniform float freq;
uniform float amp;

void main()
{
	vec3 pos = VertexPosition;
	tC = TextCoords;

	float ytheta = (counter + pos.x + offset.x - 1) * freq;
	float ztheta = (counter + pos.z + offset.z - 1) * freq * 2;

	pos.y += amp * sin(ytheta + ztheta);

	float xtheta = (counter + pos.z + ((offset.z - 1)));
	pos.x += sin(xtheta);

	float tx = cos(xtheta)/sqrt(pow(cos(xtheta),2));

	if(tx < 0)
	{
		tx = -tx;
	}

	float ty = cos(ytheta + ztheta)/sqrt(pow(cos(ytheta + ztheta),2));

	normal = normalize(vec3(ty, -tx, 1));
	
	/*if(normal.y < 0)
	{
		normal.y = -normal.y;
	}*/

	vPos = pos + offset;
	gl_Position = transform * vec4(pos, 1.0);
}