#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 texCoords;
out vec3 normal;
//out vec3 rotNormal;

uniform mat4 projection;
uniform mat4 view;
uniform float counter;

void main()
{
    texCoords = aPos;

   // mat3 rotationMatrix = mat3(cos(counter), -sin(counter), 0.0f, sin(counter), cos(counter), 0.0f, 0.0f,0.0f,1.0f);

    vec4 pos = projection * view * vec4(aPos - vec3(0,30,0) /** rotationMatrix)) * rotationMatrix*/, 1.0);

    normal = normalize(aPos - vec3(0,30,0));// /** rotationMatrix))*/ - vec3(0,0,0));
   // rotNormal = normalize(normal * rotationMatrix);
    gl_Position = pos.xyww;
}  