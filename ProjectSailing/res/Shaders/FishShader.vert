#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 2) in vec3 VertexNormal;

out vec3 Vnormal;
out vec3 Vpos;

uniform mat4 transform;
uniform float counter;

void main()
{
	float x = counter * VertexPosition.x;

	mat4 rotMaty = mat4(	cos(x),0,sin(x),0,
							0,1,0,0,
							-sin(x),0,cos(x),0,
							0,0,0,1);
					
	vec4 mPos = rotMaty * vec4(VertexPosition, 1);

	Vpos = vec3(vec4(transform * mPos).xyz);
	Vnormal = VertexNormal;
	gl_Position = transform * mPos;
}