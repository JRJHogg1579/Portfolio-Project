#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec2 TextCoords;
layout (location = 2) in vec3 VertexNormal;

out vec3 Vnormal;
out vec2 tC;
out vec3 Vpos;
uniform mat4 transform;
uniform sampler2D diffuse2;

void main()
{
	Vpos = VertexPosition;
	tC = TextCoords;
	Vnormal = VertexNormal;
	gl_Position = transform * vec4(VertexPosition, 1.0);
}