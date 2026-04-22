//Version number
#version 420 core

//Layout qualfier
layout (triangles) in;
layout (triangle_strip, max_vertices = 6) out;

in vOut {
	vec4 uv;
} gs_in[];

out vertexOut {
    vec2 tC;
} gsOut;

void main()
{
	// Bottom left
	gl_Position = gl_in[0].gl_Position;
	gsOut.tC =  gs_in[0].uv.xy;
	EmitVertex();
	
	// Bottom Right
	gl_Position = gl_in[1].gl_Position;
	gsOut.tC =   gs_in[1].uv.xz;
	EmitVertex();

	// Top left
	gl_Position = gl_in[2].gl_Position;
	gsOut.tC =  gs_in[2].uv.xw;
	EmitVertex();
	EndPrimitive();


	// Bottom right
	gl_Position = gl_in[0].gl_Position;
	gsOut.tC = gs_in[0].uv.xz;
	EmitVertex();

	// Top right
	gl_Position = gl_in[1].gl_Position;
	gsOut.tC = gs_in[1].uv.zw;
	EmitVertex();

	// Top left
	gl_Position = gl_in[2].gl_Position;
	gsOut.tC = gs_in[0].uv.xw;
	EmitVertex();
    EndPrimitive();
}  