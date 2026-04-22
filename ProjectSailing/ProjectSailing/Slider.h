#pragma once
#include "TextField.h"
#include <glm/common.hpp>

struct SliderPoint
{
	/*enum PointType
	{
		START,
		END,
		SLIDER,
		NULLTYPE
	};

public:
	PointType pointType = NULLTYPE;*/
};

class Slider
{
public:
	void Initialise(Mesh* mesh, Shader* sliderSha, Shader* fontSha, Shader* sliderHandleSha, Texture* fontTex, Texture* backTexture, Texture* handleTex, Transform* trans, std::string str, float baseValue, float max, float min);
	float GetValue() { return value; };
	void Draw(Camera* camera);
	void Update(glm::vec2 mouseScreenPos, bool leftClicked, Camera* camera);
	void CleanUp();

private:
	std::string string;
	std::string string2;
	Shader* sliderShader = nullptr;
	Shader* sliderHandleShader = nullptr;
	Texture* sliderBackTexture = nullptr;
	Texture* sliderHandleTexture = nullptr;
	Mesh* mesh = nullptr;

	Transform* transform = nullptr;
	Transform* backTransform = nullptr;
	Transform* handleTransform = nullptr;
	TextField* textField = nullptr;

	bool highlighted = false;
	bool clicked = false;

	float value = 0;
	float maxValue = 0;
	float minValue = 0;
};

