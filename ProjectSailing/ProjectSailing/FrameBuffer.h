#pragma once
#include <GL/glew.h>
#include "Shader.h"
#include <iostream>
#include "Texture.h"
class FrameBuffer
{
public:
	void Draw(GLuint activeTex);
	void GenerateFBO(float w, float h, Shader* sha, TEXTURE_TAG tex);
	void Bind();
	void Unbind();
	void CleanUp();

private:
	void CreateScreenQuad();
	GLuint FBO;
	GLuint RBO;
	GLuint CBO;
	GLuint id;
	Shader* shader = nullptr;
	unsigned int quadVAO, quadVBO;
};

