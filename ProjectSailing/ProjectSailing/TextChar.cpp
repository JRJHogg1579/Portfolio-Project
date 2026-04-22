#include "TextChar.h"

void::TextChar::Initialise(Mesh* msh, Shader* sha, Texture* tex, Transform* trans)
{
	mesh = msh;
	shader = sha;
	texture = tex;
	transform = trans;
}

void TextChar::SetChar(char c)
{
	ruv.push_back(glm::vec2(0, 1));
	ruv.push_back(glm::vec2(1, 1));
	ruv.push_back(glm::vec2(0, 0));
	ruv.push_back(glm::vec2(1, 1));
	ruv.push_back(glm::vec2(1, 0));
	ruv.push_back(glm::vec2(0, 0));

	switch (c)
	{
		case 'a':
		{
			glm::vec2 uv1 = glm::vec2(0.0f, 0.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 1.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'b':
		{
			glm::vec2 uv1 = glm::vec2(1.0f/6.0f, 0.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 1.0f/7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'c':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 0.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 1.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'd':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 0.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 1.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'e':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 0.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 1.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'f':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 0.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 1.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'g':
		{
			glm::vec2 uv1 = glm::vec2(0.0f, 1.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 2.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'h':
		{
			glm::vec2 uv1 = glm::vec2(1.0f / 6.0f, 1.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 2.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'i':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 1.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 2.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'j':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 1.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 2.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'k':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 1.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 2.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'l':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 1.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 2.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'm':
		{
			glm::vec2 uv1 = glm::vec2(0.0f, 2.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 3.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'n':
		{
			glm::vec2 uv1 = glm::vec2(1.0f / 6.0f, 2.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 3.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'o':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 2.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 3.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'p':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 2.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 3.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'q':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 2.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 3.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'r':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 2.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 3.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 's':
		{
			glm::vec2 uv1 = glm::vec2(0.0f, 3.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 4.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 't':
		{
			glm::vec2 uv1 = glm::vec2(1.0f / 6.0f, 3.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 4.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'u':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 3.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 4.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'v':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 3.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 4.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'w':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 3.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 4.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'x':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 3.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 4.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'y':
		{
			glm::vec2 uv1 = glm::vec2(0.0f, 4.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 5.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case 'z':
		{
			glm::vec2 uv1 = glm::vec2(1.0f / 6.0f, 4.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 5.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '1':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 4.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 5.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '2':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 4.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 5.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '3':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 4.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 5.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '4':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 4.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 5.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '5':
		{
			glm::vec2 uv1 = glm::vec2(0.0f, 5.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 6.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '6':
		{
			glm::vec2 uv1 = glm::vec2(1.0f / 6.0f, 5.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 6.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '7':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 5.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 6.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '8':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 5.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 6.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '9':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 5.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 6.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '0':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 5.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 6.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '.':
		{
			glm::vec2 uv1 = glm::vec2(0.0f / 6.0f, 6.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(1.0f / 6.0f, 7.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case ',':
		{
			glm::vec2 uv1 = glm::vec2(1.0f / 6.0f, 6.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(2.0f / 6.0f, 7.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case ' ':
		{
			glm::vec2 uv1 = glm::vec2(2.0f / 6.0f, 6.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(3.0f / 6.0f, 7.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '(':
		{
			glm::vec2 uv1 = glm::vec2(3.0f / 6.0f, 6.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(4.0f / 6.0f, 7.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case ')':
		{
			glm::vec2 uv1 = glm::vec2(4.0f / 6.0f, 6.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(5.0f / 6.0f, 7.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		case '-':
		{
			glm::vec2 uv1 = glm::vec2(5.0f / 6.0f, 6.0f / 7.0f);
			glm::vec2 uv2 = glm::vec2(6.0f / 6.0f, 7.0f / 7.0f);
			uv.push_back(glm::vec2(uv1.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			uv.push_back(glm::vec2(uv2.x, uv2.y));
			uv.push_back(glm::vec2(uv2.x, uv1.y));
			uv.push_back(glm::vec2(uv1.x, uv1.y));
			break;
		}
		default:
			std::cerr << "CHAR ERROR" << ": unexpected char type entered" << '\n';
	}

}

void TextChar::Draw(Camera* camera)
{	
	mesh->UpdateTexBuffer(uv);

	GLuint t1L = glGetUniformLocation(texture->getID(), "diffuse"); //texture 1 location

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, texture->getID());
	glUniform1i(t1L, 1);

	mesh->draw();
}

void TextChar::Cleanup()
{
	delete transform;
	transform = nullptr;
}