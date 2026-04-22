#version 400

in vec2 tC;
in vec3 Vpos;
in vec3 Vnormal;
uniform sampler2D grassTexture;
uniform sampler2D rockTexture;
uniform sampler2D sandTexture;
uniform vec3 sunPos;
uniform mat4 modelMatrix;
uniform float maxHeight;

out vec4 FragColour;

void main()
{
	vec4 baseColour;

	// Find normal
	vec3 normal;
	normal = mat3(transpose(inverse(modelMatrix))) * Vnormal;

	// Set light direction
	vec3 lightDir = vec3(normalize(vec3(Vpos.x + 50, Vpos.y, Vpos.z + 50) - sunPos));

	// Set light intensity (min value 0.4)
	float intensity;
	intensity = max(dot(normal, -lightDir), 0.1f);

	vec3 colour;
	// If the height is above 3/4 of max heighht then add snow weighting
	if(Vpos.y < maxHeight * 0.75f)
	{
		float rockWeight = 0.0f;
		float sandWeight = 0.0f;
		float grassWeight = 0.0f;

		// Find the weighting of the rock texture depending on the y component of the normal (steepness)
		if(normal.y < 0.4)
		{
			rockWeight = 1;
		}
		else if(normal.y < 0.6)
		{
			rockWeight = 1 - normal.y;
		}

		// Find the weighting of the sand texture
		if(Vpos.y < maxHeight/3)
		{
			colour = vec3(texture2D(sandTexture, tC));
		}
		else if(Vpos.y < maxHeight / 4)
		{
			sandWeight = (1 - (Vpos.y / maxHeight));
			grassWeight = 1 - sandWeight;
			colour = vec3((texture2D(grassTexture, tC) * grassWeight) + (texture2D(sandTexture, tC) * sandWeight));
		}
		else 
		{
			colour = vec3(texture2D(grassTexture, tC));
		}

		// Mix the sand/grass texture with the rock texture to get the final colour
		colour = vec3(colour * (1 - rockWeight) + vec3(texture2D(rockTexture, tC) * rockWeight));

		// Set the frag to be the final colour * the lighting intensity
		baseColour = vec4(colour * intensity, 1.0f);
	}
	else
	{
		float snowWeight = 0.0f;

		snowWeight = pow(Vpos.y/maxHeight, 3);
		
		baseColour = vec4((vec4(colour,1.0) * (1 - snowWeight) + vec4(1.0f,1.0f,1.0f,1.0f) * snowWeight)) * intensity;
	}

	// Stuff for adding orange at dawn
	float orangeWeight = 0;
	vec3 lightToCentre = normalize(sunPos - vec3(100,0,100)); 
	float dawnPower = (sqrt(pow(lightToCentre.y, 2)) - 0.5) * -4;
	vec4 orange = vec4(1, 0.37, 0.12, 1);

	if(lightToCentre.y > -0.5 && lightToCentre.y < 0.5)
	{
		orangeWeight = dot(normal, -lightDir) * dawnPower;
	}

	// Add weighted orange colour at dawn/dusk
	FragColour = vec4(baseColour * (1 - orangeWeight) + orange *  orangeWeight);
}

