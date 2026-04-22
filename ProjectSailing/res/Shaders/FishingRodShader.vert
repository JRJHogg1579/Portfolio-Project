#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec2 TextCoords;

out vec2 tC;//name must be different
uniform mat4 transform;
uniform float flex;

void main()
{
	float y = VertexPosition.y / 16;

	

	// Rotate the fishing rod around the x axis by the flex * the y position of the vertex
	mat4 rotMatx = mat4(	1,0,0,0,
							0,cos(flex * y),-sin(flex * y),0,
							0,sin(flex * y),cos(flex * y),0,
							0,0,0,1);
					
	vec4 mPos = rotMatx * vec4(VertexPosition, 1);

	tC = TextCoords;
	gl_Position = rotMatx * transform * mPos;
}