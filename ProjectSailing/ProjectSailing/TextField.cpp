#include "TextField.h"

void TextField::Initialise(Mesh* msh, Shader* sha, Texture* tex, Transform* trans)
{
	mesh = msh;
	shader = sha;
	texture = tex;
	transform = trans;
}


void TextField::SetString(std::string s)
{
	for (int i = 0; i < s.size(); i++)
	{
		chars.push_back(new TextChar);

		Transform* trans = new Transform(*transform);
		trans->SetPos(*transform->GetPos() + glm::vec3(i * transform->GetScale()->x, 0, 0));

		chars.back()->Initialise(mesh, shader, texture, trans);
		chars.back()->SetChar(s[i]);
	}
}

void TextField::SetString(int s)
{

}

void TextField::SetString(float s)
{

}

void TextField::ChangeString(std::string s)
{
	for (int i = 0; i < chars.size(); i++)
	{
		chars[i]->Cleanup();
		delete chars[i];
		chars[i] = nullptr;
	}
	chars.clear();

	SetString(s);
}

void TextField::Draw(Camera* camera)
{
	shader->Bind();

	shader->setBool("highlighted", false);
	shader->setBool("clicked", false);

	DrawChars(camera);
}

void TextField::Cleanup()
{
	for (int i = 0; i < chars.size(); i++)
	{
		chars[i]->Cleanup();
		delete chars[i];
		chars[i] = nullptr;
	}
	chars.clear();

	delete transform;
	transform = nullptr;
}

void TextField::DrawChars(Camera* camera)
{
	for (int i = 0; i < chars.size(); i++)
	{
		shader->Update(*chars[i]->GetTransform(), *camera);
		chars[i]->Draw(camera);
	}
}

void TextField::SetUIPos(glm::vec3 pos)
{
	transform->SetPos(pos);

	for (int i = 0; i < chars.size(); i++)
	{
		chars[i]->GetTransform()->SetPos(*transform->GetPos() + glm::vec3(i * transform->GetScale()->x, 0, 0));
	}
}