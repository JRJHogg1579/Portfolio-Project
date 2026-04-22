#version 420 core
out vec4 FragColor;

in vec3 TexCoords;
in vec3 normal;

// Using a skybox instead of a sphere was probably a mistake, it ugli

uniform vec3 sunPos;

layout (binding = 5) uniform samplerCube dayTex;
layout (binding = 6) uniform samplerCube nightTex;


void main()
{   
    vec4 colour;

    vec3 lightDir = normalize(sunPos - vec3(0,0,0));

    float dawnAmount = 0;

    vec4 dayCol = texture(dayTex, TexCoords);
    vec4 nightCol = texture(nightTex, TexCoords);

    float d = dot(normal, lightDir);

    if(d < 0)
    {
        d = -d;
    }

    float y = lightDir.y;
    if(y < 0)
    {
        y = -y;
    }

    dawnAmount = d * 2 * (1 - y);


    if(dot(normal, lightDir) > 0.0)
    {
        colour = mix(dayCol, vec4(1,0.5,0,1), dawnAmount);
    }
    else if(dot(normal, lightDir) < 0.0 && dot(normal, lightDir) > -0.25)
    {
        colour = mix(dayCol, nightCol, -dot(normal,lightDir) * 4);
    }
    else
    {
        colour = nightCol;
    }



    FragColor = colour;
    
}