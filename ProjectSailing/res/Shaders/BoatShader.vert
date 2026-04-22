#version 400

layout (location = 0) in vec3 VertexPosition;
layout (location = 1) in vec2 TextCoords;
layout (location = 2) in vec3 VertexNormal;

out vec2 tC;//name must be different
out vec3 Vnormal;
out vec3 Vpos;

uniform mat4 transform;
uniform float forwardy;
uniform float roty;
uniform vec3 forwardVec;
uniform vec3 tpos;
uniform bool mast;
uniform float mrot;

void main()
{
	vec4 vp1 = vec4(VertexPosition, 1.0);

	mat4 mrotMaty;





	// This shit kinda works idk

	vec3 vecbetween = normalize(tpos - vec3(tpos.x + forwardVec.x, forwardy, tpos.z + forwardVec.z));
	
	float pitch = atan(-forwardVec.z, sqrt(vecbetween.x * vecbetween.x + vecbetween.y * vecbetween.y));

	pitch += 3.14 / 3;

	mat4 rotMatx = mat4(	1,0,0,0,
					0,cos(pitch),-sin(pitch),0,
					0,sin(pitch),cos(pitch),0,
					0,0,0,1);
	
	mat4 rotMaty = mat4(cos(roty),0,sin(roty),0,
					0,1,0,0,
					-sin(roty),0,cos(roty),0,
					0,0,0,1);

	mat4 rotMat = rotMatx * rotMaty;

	vec4 vp2;

	// If the shader is working on the mast
	// This is scuffed, will fix if have time
	if(mast)
	{

		mrotMaty = mat4(cos(mrot),0,sin(mrot),0,
					0,1,0,0,
					-sin(mrot),0,cos(mrot),0,
					0,0,0,1);


		vp1 *= mrotMaty;
		vp1 -= vec4(forwardVec.x * 4, 0, forwardVec.z * 4, 0);// * 4;

	}


	Vpos = vec3(vec4(transform * vp2).xyz);
	vp2 = rotMat * vp1;
	Vnormal = vec3((rotMat * vec4(VertexNormal, 1)).xyz);
	tC = TextCoords;
	gl_Position = transform * vp2;
}