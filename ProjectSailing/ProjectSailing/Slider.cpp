//#include "Slider.h"
//
//void Slider::Initialise(Mesh* msh, Shader* sliderSha, Shader* fontSha, Shader* sliderHandleSha, Texture* fontTex, Texture* backTexture, Texture* handleTex, Transform* trans, std::string str, float baseValue, float max, float min)
//{
//	mesh = msh;
//	sliderShader = sliderSha;
//	sliderHandleShader = sliderHandleSha;
//	sliderBackTexture = backTexture;
//	sliderHandleTexture = handleTex;
//	transform = trans;
//
//	maxValue = max;
//	minValue = min;
//	value = baseValue;
//
//	Transform* textTrans = new Transform(*transform);
//	textTrans->SetPos(*textTrans->GetPos() + glm::vec3(0, -1, 0));
//	textTrans->SetScale(glm::vec3(0.5f, 0.5f, 0.5f));
//
//	string = str;
//	std::string numStr = std::to_string(baseValue);
//	string2 = string + ' ' + numStr;
//
//	textField = new TextField(objectManager->GetID());
//	textField->Initialise(msh, fontSha, fontTex, textTrans);
//	textField->SetString(string2);
//
//	backTransform = new Transform(*trans);
//	backTransform->SetScale(glm::vec3(transform->GetScale()->x * 8.0f, transform->GetScale()->y, transform->GetScale()->z));
//
//	handleTransform = new Transform(*trans);
//	handleTransform->SetPos(*transform->GetPos() + glm::vec3((1.0f / (((maxValue - minValue) / value))) - (transform->GetScale()->x / 2) * handleTransform->GetScale()->x, 0.0f, 0.0f));
//	handleTransform->SetScale(glm::vec3(transform->GetScale()->y));
//}
//
//void Slider::Draw(Camera* camera)
//{
//	textField->Draw(camera);
//
//
//	sliderShader->Bind();
//
//	sliderShader->Update(*backTransform, *camera);
//
//	GLuint t1L = glGetUniformLocation(sliderBackTexture->getID(), "diffuse"); //texture 1 location
//	glActiveTexture(GL_TEXTURE1);
//	glBindTexture(GL_TEXTURE_2D, sliderBackTexture->getID());
//	glUniform1i(t1L, 1);
//
//
//	glEnable(GL_BLEND);
//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//	mesh->draw();
//	glDisable(GL_BLEND);
//
//
//	sliderHandleShader->Bind();
//
//	sliderHandleShader->Update(*handleTransform, *camera);
//	sliderHandleShader->setBool("highlighted", highlighted);
//	sliderHandleShader->setBool("clicked", clicked);
//
//	t1L = glGetUniformLocation(sliderHandleTexture->getID(), "diffuse"); //texture 1 location
//	glActiveTexture(GL_TEXTURE1);
//	glBindTexture(GL_TEXTURE_2D, sliderHandleTexture->getID());
//	glUniform1i(t1L, 1);
//
//	mesh->draw();
//
//}
//
//void Slider::Update(glm::vec2 mouseScreenPos, bool leftClicked, Camera* camera)
//{
//	// Update the position of the slider
//	handleTransform->SetPos(*transform->GetPos() + glm::vec3(((1.0f / (((maxValue - minValue) / value))) * backTransform->GetScale()->x) - (handleTransform->GetScale()->x / 2.0f), 0.0f, 0.0f));
//
//	// Change the string to be the same as the value of the slider
//	std::string numStr = std::to_string(value);
//	string2 = string + ' ' + numStr;
//
//	textField->ChangeString(string2);
//
//	// Get the screen position of two opposing corners of the button
//	glm::vec3 point1 = glm::project(glm::vec3(handleTransform->GetPos()->x, handleTransform->GetPos()->y, handleTransform->GetPos()->z), camera->GetView(), camera->GetProjection(), glm::vec4(0, 0, 1920, 1080));
//	glm::vec3 point2 = glm::project(glm::vec3(handleTransform->GetPos()->x + handleTransform->GetScale()->x, handleTransform->GetPos()->y + handleTransform->GetScale()->y, handleTransform->GetPos()->z), camera->GetView(), camera->GetProjection(), glm::vec4(0, 0, 1920, 1080));
//
//
//	// Check if the mouse is inside of the box (y is flipped with glm project)
//	if (mouseScreenPos.x > point1.x && mouseScreenPos.x < point2.x && mouseScreenPos.y < 1080 - point1.y && mouseScreenPos.y > 1080 - point2.y)
//	{
//		highlighted = true;
//	}
//	else if (!leftClicked)
//	{
//		highlighted = false;
//	}
//
//	// Check if the player has clicked on the button
//	if (highlighted && leftClicked)
//	{
//		clicked = true;
//	}
//	else if(!leftClicked)
//	{
//		clicked = false;
//	}
//
//	if (clicked)
//	{
//		// Get the edges of the slider's back
//		glm::vec3 point3 = glm::project(glm::vec3(backTransform->GetPos()->x, backTransform->GetPos()->y, backTransform->GetPos()->z), camera->GetView(), camera->GetProjection(), glm::vec4(0, 0, 1920, 1080));
//		glm::vec3 point4 = glm::project(glm::vec3(backTransform->GetPos()->x + backTransform->GetScale()->x, backTransform->GetPos()->y + backTransform->GetScale()->y, backTransform->GetPos()->z), camera->GetView(), camera->GetProjection(), glm::vec4(0, 0, 1920, 1080));
//
//		// Find how far along the slider the mouse's x position is
//		float relEndPoint = point4.x - point3.x;
//		float relMousePoint = mouseScreenPos.x - point3.x;
//		float valMult = relMousePoint / relEndPoint;
//
//		// Calculate a new value for the slider
//		value = (maxValue - minValue) * valMult;
//
//		// Clamp the value to min and max
//		if (value < minValue)
//		{
//			value = minValue;
//		}
//		else if (value > maxValue)
//		{
//			value = maxValue;
//		}
//	}
//
//}
//
//void Slider::CleanUp()
//{
//	delete transform;
//	transform = nullptr;
//
//	delete backTransform;
//	backTransform = nullptr;
//
//	delete handleTransform;
//	handleTransform = nullptr;
//
//	textField->CleanUp();
//	delete textField;
//	textField = nullptr;
//}
