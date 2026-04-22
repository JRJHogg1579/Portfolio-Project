#version 400 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texcoord;


layout(std140) uniform Matrices {
    mat4 model;
    mat4 view;
    mat4 projection;
};

/*layout(std140) uniform Transform {
    vec3 worldPos;
    vec3 worldRot;
    vec3 worldScale;
};*/

//out vec2 TexCoords;

void main()
{
// Maybe move this shit to compute shader
    /*mat4 translationMat = mat4( 1, 0, 0, worldPos.x,
                                0, 1, 0, worldPos.y,
                                0, 0, 1, worldPos.z,
                                0, 0, 0, 1);


    mat4 rotx = mat4(   1, 0, 0, 0,
                        0, cos(worldRot.x),  sin(worldRot.x), 0,
                        0, -sin(worldRot.x), cos(worldRot.x), 0,
                        0, 0, 0, 1);

    mat4 roty = mat4(   cos(worldRot.y), 0, -sin(worldRot.y), 0,
                        0, 1, 0, 0,
                        sin(worldRot.y), 0, cos(worldRot.x), 0,
                        0, 0, 0, 1);

    mat4 rotz = mat4(   cos(worldRot.z), -sin(worldRot.z), 0, 0,
                        sin(worldRot.z), cos(worldRot.z),  0, 0,
                        0, 0, 1, 0,
                        0, 0, 0, 1);







    mat4 rotationMat = rotz*roty*rotz;

    mat4 scaleMat = mat4(   vec4( worldScale.x, 0, 0, 0),
                            vec4( 0, worldScale.y, 0, 0),
                            vec4( 0, 0, worldScale.z, 0),
                            vec4( 0, 0, 0, 1));
                            
    mat4 model = translationMat * rotationMat * scaleMat;  */ 


    vec4 worldPosition = model * vec4(position, 1.0);

    //TexCoords = texcoord;
    gl_Position = projection * view * worldPosition;

}