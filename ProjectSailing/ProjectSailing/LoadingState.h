#pragma once
#include "Canvas.h"
#include "SailingState.h"

struct MeshLoad
{
	MeshLoad(std::string name, MESH_TAG mtag) : filename(name), tag(mtag) {}
	std::string filename;
	MESH_TAG tag;
};

struct TextureLoad
{
	TextureLoad(std::string name, TEXTURE_TAG ttag) : filename(name), tag(ttag) {}
	std::string filename;
	TEXTURE_TAG tag;
};

struct ShaderLoad
{
	ShaderLoad(std::string name1, std::string name2, SHADER_TAG stag) : vert(name1), frag(name2), tag(stag) {}
	ShaderLoad(std::string name1, std::string name2, std::string name3, SHADER_TAG stag) : vert(name1), geom(name2), frag(name3), tag(stag) { geo = true; }

	std::string vert;
	std::string geom;
	std::string frag;
	SHADER_TAG tag;
	bool geo = false;
};

class LoadingState : public GameStateBase
{
public:
	void Initialise() override;
	void Update(float dt) override;
	void Cleanup() override;

private:
	StateMachine* stateMachine = nullptr;
	InputHandler* inputHandler = nullptr;
	RenderManager* renderManager = nullptr;
	RuntimeManager* runtimeManager = nullptr;
	ResourceManager* resourceManager = nullptr;
	ObjectManager* objectManager = nullptr;

	Canvas* background = nullptr;
	TextField* loadingText = nullptr;

	int loadingState = 0;
	int loadNum = 0;

	MenuButton* continueButton = nullptr;

	std::vector<MeshLoad*> meshList;
	std::vector<TextureLoad*> texList;
	std::vector<ShaderLoad*> shaderList;


	// Options Stuff

	MenuButton* returnButton = nullptr;
	MenuButton* controlsButton = nullptr;
	MenuButton* controlsReturnButton = nullptr;
	MenuButton* sQuitButton = nullptr;
	MenuButton* quitButton = nullptr;

	TextField* optionsText = nullptr;

	TextField* optionsCtrlTitle = nullptr;
	TextField* optionsCtrlText1 = nullptr;
	TextField* optionsCtrlText2 = nullptr;
	TextField* optionsCtrlText3 = nullptr;
	TextField* optionsCtrlText4 = nullptr;
	TextField* optionsCtrlText5 = nullptr;

};

