#include "Application.h"

int main(int argc, char** argv) //argument used to call SDL main
{
	// Seed rand
	srand((unsigned)time(NULL));

	// Run the program
	Application* app;
	app = new Application;

	app->Initialise();

	while (app->running)
	{
		app->Update();
		app->Render();
	}

	app->Cleanup();

	delete app;
	app = nullptr;
	
	return 0;
}