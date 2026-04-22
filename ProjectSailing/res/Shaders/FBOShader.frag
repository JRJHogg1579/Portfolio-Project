#version 420 core

layout (binding = 1) uniform sampler2D screenTexture;

uniform float shake;
in vec2 TexCoords;

out vec4 FragColor;


void main()
{ 
   vec4 colour = texture(screenTexture, vec2(TexCoords.x, TexCoords.y + shake / 100));
   vec4 finalColour;

   if(colour == vec4(1,0,0,1))
   {
        finalColour = vec4(0, 0, 0, 0);
   }
   else
   {
        finalColour = colour;
   }

    FragColor = finalColour;
}