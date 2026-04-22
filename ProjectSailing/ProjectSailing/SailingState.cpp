#include "SailingState.h"

void SailingState::Initialise()
{
	renderManager = &RenderManager::GetInstance();
	resourceManager = &ResourceManager::GetInstance();
	runtimeManager = &RuntimeManager::GetInstance();
	objectManager = &ObjectManager::GetInstance();
	inputHandler = &InputHandler::GetInstance();
	stateMachine = &StateMachine::GetInstance();
	optionManager = &OptionManager::GetInstance();

	inputHandler->SetMouseLook(true);
	inputHandler->SetCursorVisibility(false);


	objectManager->skybox->SetRenderEnabled(true);

	Transform* sunTrans = new Transform(glm::vec3(0, 100, 0));
	sunTrans->SetScale(glm::vec3(10, 10, 10));
	sun = new Sun(objectManager->GetID());
	sun->Initialise(sunTrans, resourceManager->GetMesh(BALL_MESH), resourceManager->GetShader(BASE_SHADER), resourceManager->GetTexture(SAND_TEXTURE));
	objectManager->aosGameObjects.push_back(sun);

	objectManager->GetSkybox()->SetSun(sun);

	Transform* waterTrans = new Transform(glm::vec3(-200, 0, -200));

	water = new Water(objectManager->GetID());
	water->Initialise(waterTrans, resourceManager->GetMesh(WATER_MESH), resourceManager->GetShader(WATER_SHADER), resourceManager->GetTexture(SAND_TEXTURE), renderManager->GetPlayerCamera());
	water->SetSunPos(sun->GetPosition());
	water->SetObjectType(WATER);
	objectManager->aosGameObjects.push_back(water);

	Transform* islandTransform = new Transform(glm::vec3(100, -8, 100));

	island = new Island(objectManager->GetID());
	island->Initialise(islandTransform, resourceManager->GetMesh(ISLAND_MESH1), resourceManager->GetShader(TERRAIN_SHADER), resourceManager->GetTexture(GRASS_TEXTURE), resourceManager->GetTexture(ROCK_TEXTURE), resourceManager->GetTexture(SAND_TEXTURE),"..\\res\\Islands\\Island1\\terrain.txt", "..\\res\\Islands\\Island1\\heightMap.jpg", "..\\res\\Islands\\Island1\\normalMap.jpg");
	objectManager->aosGameObjects.push_back(island);

	Transform* boatTrans = new Transform(glm::vec3(0, 0, 0));

	boat = new Boat(objectManager->GetID());
	boat->Initialise(boatTrans, resourceManager->GetMesh(BOAT_MESH), resourceManager->GetMesh(MAST_MESH), resourceManager->GetMesh(BOAT_MESH), resourceManager->GetShader(BOAT_SHADER), resourceManager->GetTexture(WOOD_TEXTURE), resourceManager->GetTexture(CLOTH_TEXTURE), water);
	boat->SetSunPos(sun->GetPosition());
	objectManager->aosGameObjects.push_back(boat);

	boat->Update(0.1f);
	boat->SetAnchored(true);

	Transform* windIconTrans = new Transform(glm::vec3(35.0f, -15.0f, -15.0f));
	windIconTrans->SetScale(glm::vec3(5, 5, 0));

	windIcon = new Icon(objectManager->GetID());
	windIcon->Initialise(windIconTrans, resourceManager->GetMesh(CENTRE_SQUARE_MESH), resourceManager->GetShader(BASE_SHADER), resourceManager->GetTexture(ARROW_TEXTURE));
	objectManager->uiObjects.push_back(windIcon);

	windIcon->SetRenderEnabled(false);
	windIcon->SetUpdateEnabled(false);

	windDirection = glm::vec3(0, 0, -1);

	Transform* boatPromptTrans = new Transform;
	boatPromptTrans->SetPos(glm::vec3(0, 0, -15.0f));

	boatPrompt = new TextField(objectManager->GetID());
	boatPrompt->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), boatPromptTrans);
	boatPrompt->SetUIPos(*boatPromptTrans->GetPos());
	boatPrompt->SetString("enter boat (f)");
	objectManager->uiObjects.push_back(boatPrompt);


	Transform* speedUiTrans = new Transform(glm::vec3(-40.0f, -15.0f, -15.0f));
	speedUi = new TextField(objectManager->GetID());
	speedUi->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), speedUiTrans);
	speedUi->SetRenderEnabled(false);
	speedUi->SetString("speed ");
	objectManager->uiObjects.push_back(speedUi);

	Transform* exitUiTrans = new Transform(*speedUiTrans);
	exitUiTrans->SetPos(*exitUiTrans->GetPos() + glm::vec3(0, 1, 0));
	exitUi = new TextField(objectManager->GetID());
	exitUi->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), exitUiTrans);
	exitUi->SetRenderEnabled(false);
	exitUi->SetString("exit (f)");
	objectManager->uiObjects.push_back(exitUi);

	Transform* rowingUiTrans = new Transform(*exitUiTrans);
	rowingUiTrans->SetPos(*rowingUiTrans->GetPos() + glm::vec3(0, 1, 0));
	rowingUi = new TextField(objectManager->GetID());
	rowingUi->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), rowingUiTrans);
	rowingUi->SetRenderEnabled(false);
	rowingUi->SetString("rowing mode (c)");
	objectManager->uiObjects.push_back(rowingUi);

	Transform* anchorUiTrans = new Transform(*rowingUiTrans);
	anchorUiTrans->SetPos(*anchorUiTrans->GetPos() + glm::vec3(0, 1, 0));
	anchorUi = new TextField(objectManager->GetID());
	anchorUi->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), anchorUiTrans);
	anchorUi->SetRenderEnabled(false);
	anchorUi->SetString("anchor (space)");
	objectManager->uiObjects.push_back(anchorUi);

	Transform* scoreUiTrans = new Transform;
	scoreUiTrans->SetPos(glm::vec3(-35, 20, -15));
	scoreUi = new TextField(objectManager->GetID());
	scoreUi->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), scoreUiTrans);
	scoreUi->SetString("score - 0");
	objectManager->uiObjects.push_back(scoreUi);

	Transform* rodTrans = new Transform(glm::vec3(2.74705f, -1.48354f, -1.37483f));

	rod = new FishingRod(objectManager->GetID());
	rod->Initialise(rodTrans, resourceManager->GetMesh(FISHING_ROD_MESH), resourceManager->GetShader(FISHING_ROD_SHADER), resourceManager->GetTexture(WOOD_TEXTURE), resourceManager->GetTexture(STRING_TEXTURE));
	rod->SetRenderEnabled(false);
	rod->SetUpdateEnabled(false);
	objectManager->equipmentObjects.push_back(rod);

	Transform* fishTrans = new Transform(glm::vec3(0, 0, 0));

	fish = new Fish(objectManager->GetID());
	fish->Initialise(fishTrans, resourceManager->GetMesh(FISH_MESH), resourceManager->GetShader(FISH_SHADER));
	fish->SetSunPos(sun->GetPosition());
	fish->SetRenderEnabled(false);
	fish->SetUpdateEnabled(false);
	objectManager->aosGameObjects.push_back(fish);

	fishing = false;

	if (!optionManager->GetNewGame())
	{
		LoadGame();
	}
}

void SailingState::Update(float dt)
{	
	if (runtimeManager->GetSandQ())
	{
		SaveGame();
	}

	HandleInput(dt);
	UpdateTimers(dt);
	UpdatePlayerMovement(dt);

	if (!fish->GetCollected())
	{
		glm::vec3 vec = *fish->GetPosition() - renderManager->GetPlayerCamera()->GetPos();
		fish->SetDirection(glm::normalize(vec));

		if (glm::length(vec) < 1.0f)
		{
			fish->Collect();
			score++;

			std::string s = "score - " + std::to_string(score);

			scoreUi->ChangeString(s);
		}
	}

	if (windChangeCooldown <= 0.0f)
	{
		ChangeWindDirection();
	}

	UpdateWindDirection();


	island->SetSunPos(*sun->GetPosition());
	boat->SetWindDirection(windDirection);


	if (playerState == SAILING)
	{
		UpdateBoatUI();
	}

	if (glm::distance(*boat->GetPosition(), renderManager->GetPlayerCamera()->GetPos()) <= 10.0f && playerState != SAILING)
	{
		boatPrompt->SetRenderEnabled(true);

		glm::vec2 res = optionManager->GetResolution();

		glm::vec3 boatpos = *boat->GetPosition();
		glm::vec3 boatScreenPos = glm::project(boatpos, renderManager->GetPlayerCamera()->GetView(), renderManager->GetPlayerCamera()->GetProjection(), glm::vec4(0, 0, res.x, res.y));

		glm::vec2 v = glm::vec2((2.0f * (boatScreenPos.x + 0.5f) / res.x - 1), (1.0f - 2.0f * (boatScreenPos.y + 0.5) / res.y));


		boatPrompt->SetUIPos(glm::vec3(v.x * 43.0f, -v.y * 24.0f, -5.0f));
	}
	else
	{
		boatPrompt->SetRenderEnabled(false);
	}

	if (island->IsOnIsland(renderManager->GetPlayerCamera()->GetPos()))
	{
		// Get the position of the player relative to the island
		glm::vec3 iPos = glm::vec3(renderManager->GetPlayerCamera()->GetPos().x - island->GetPosition()->x, 0, renderManager->GetPlayerCamera()->GetPos().z - island->GetPosition()->z);

		float terrainHeight = island->GetTerrainHeightAt((int)iPos.x, (int)iPos.z) + 2.0f;

		if (renderManager->GetPlayerCamera()->GetPos().y <= terrainHeight)
		{
			//renderManager->GetPlayerCamera()->SetPos(glm::vec3(iPos.x + island->GetPosition()->x, island->GetTerrainHeightAt((int)iPos.x, (int)iPos.z) + 2.0f, iPos.z + island->GetPosition()->z));
			playerState = WALKING;
		}
		else
		{
			playerState = FALLING;
		}
	}

	if (saved)
	{
		runtimeManager->Quit();
	}
}

void SailingState::HandleInput(float dt)
{
	if (inputHandler->IsKeyDown(ESCAPE))
	{
		stateMachine->previousState = stateMachine->currentState;
		stateMachine->nextState = new OptionsState;
	}

	if (inputHandler->IsKeyDown(F1))
	{
		if (playerState != FREECAM)
		{
			playerState = FREECAM;
		}
		else
		{
			playerState = SWIMMING;
		}
	}

	if (inputHandler->IsKeyDown(F2))
	{
		renderManager->SetUiEnabled(!renderManager->GetUiEnabled());
	}

	if (playerState == FREECAM)
	{
		if (inputHandler->IsKeyDown(W))
		{
			renderManager->GetPlayerCamera()->MoveForward(playerSpeed * dt);
		}

		if (inputHandler->IsKeyDown(S))
		{
			renderManager->GetPlayerCamera()->MoveForward(-playerSpeed * dt);
		}

		if (inputHandler->IsKeyDown(A))
		{
			renderManager->GetPlayerCamera()->MoveRight(playerSpeed * dt);
		}

		if (inputHandler->IsKeyDown(D))
		{
			// This is backwards cant remember why
			renderManager->GetPlayerCamera()->MoveRight(-playerSpeed * dt);
		}

		if (inputHandler->IsKeyDown(SPACE))
		{
			renderManager->GetPlayerCamera()->MoveUp(playerSpeed * dt);
		}

		if (inputHandler->IsKeyDown(SHIFT))
		{
			renderManager->GetPlayerCamera()->MoveUp(-playerSpeed * dt);
		}
	}
	else if (playerState == SWIMMING)
	{
		Camera* cam = renderManager->GetPlayerCamera();
		if (inputHandler->IsKeyDown(W))
		{
			playerVel += cam->GetForwardVec() * playerSpeed * dt;
		}

		if (inputHandler->IsKeyDown(S))
		{
			playerVel -= cam->GetForwardVec() * playerSpeed * dt;
		}

		if (inputHandler->IsKeyDown(A))
		{
			playerVel += cam->GetRightVec() * playerSpeed * dt;
		}

		if (inputHandler->IsKeyDown(D))
		{
			// This is backwards cant remember why
			playerVel -= cam->GetRightVec() * playerSpeed * dt;
		}

		if (glm::length(playerVel) >= 10.0f * dt)
		{
			playerVel = glm::normalize(playerVel) * 10.0f * dt;
		}

		/*if (inputHandler->IsKeyDown(SPACE))
		{
			if (playerState != FALLING)
			{ // BUGGED TO SHIT
				renderManager->GetPlayerCamera()->SetPos(renderManager->GetPlayerCamera()->GetPos() + glm::vec3(0, 3, 0));
				playerVel.y = 10.0f * dt;
				playerState = FALLING;
			}
		}*/
	}
	else if (playerState == WALKING)
	{
		Camera* cam = renderManager->GetPlayerCamera();
		if (inputHandler->IsKeyDown(W))
		{
			playerVel += cam->GetForwardVec() * playerSpeed * dt;
		}

		if (inputHandler->IsKeyDown(S))
		{
			playerVel -= cam->GetForwardVec() * playerSpeed * dt;
		}

		if (inputHandler->IsKeyDown(A))
		{
			playerVel += cam->GetRightVec() * playerSpeed * dt;
		}

		if (inputHandler->IsKeyDown(D))
		{
			// This is backwards cant remember why
			playerVel -= cam->GetRightVec() * playerSpeed * dt;
		}

		if (glm::length(playerVel) >= 3.0f * dt)
		{
			playerVel = glm::normalize(playerVel) * 3.0f * dt;
		}

		if (inputHandler->IsKeyDown(SPACE))
		{
			if (playerState != FALLING)
			{
				renderManager->GetPlayerCamera()->SetPos(renderManager->GetPlayerCamera()->GetPos() + glm::vec3(0, 1, 0));
				playerVel.y + 10.0f;
				playerState = FALLING;
			}
		}
	}


	if (boatmodeCooldown <= 0.0f)
	{
		if (inputHandler->IsKeyDown(F))
		{
			if (playerState != SAILING)
			{
				if (glm::distance(*boat->GetPosition(), renderManager->GetPlayerCamera()->GetPos()) <= 10.0f && playerState != SAILING)
				{
					// If the player enters the boat
					playerState = SAILING;
					boatmodeCooldown = 0.5f;

					speedUi->SetRenderEnabled(true);
					exitUi->SetRenderEnabled(true);
					rowingUi->SetRenderEnabled(true);
					anchorUi->SetRenderEnabled(true);

					windIcon->SetRenderEnabled(true);
					windIcon->SetUpdateEnabled(true);

					playerVel = glm::vec3(0, 0, 0);
				}
			}
			else
			{
				// If the player exits the boat

				playerState = SWIMMING;
				boatmodeCooldown = 0.5f;

				speedUi->SetRenderEnabled(false);
				exitUi->SetRenderEnabled(false);
				rowingUi->SetRenderEnabled(false);
				anchorUi->SetRenderEnabled(false);

				windIcon->SetRenderEnabled(false);
				windIcon->SetUpdateEnabled(false);

				boat->SetAnchored(true);
				boat->SetRowing(false);

				Camera* cam = renderManager->GetPlayerCamera();
				cam->SetPos(cam->GetPos() + cam->GetRightVec() * 3.0f);

				fishing = false;
			}
		}
	}


	if (playerState == SAILING)
	{
		if (inputHandler->IsKeyDown(Q))
		{
			boat->RotateMastCW(dt);
		}

		if (inputHandler->IsKeyDown(E))
		{
			boat->RotateMastCCW(dt);
		}

		if (inputHandler->IsKeyDown(D))
		{
			boat->SteerRight(dt);
		}

		if (inputHandler->IsKeyDown(A))
		{
			boat->SteerLeft(dt);
		}

		if (anchorCooldown <= 0.0f)
		{
			if (inputHandler->IsKeyDown(SPACE))
			{
				boat->SetAnchored(!boat->GetAnchored());
				anchorCooldown = 0.5f;
			}
		}

		if (rowingCooldown <= 0.0f)
		{
			if (inputHandler->IsKeyDown(C))
			{
				boat->SetRowing(!boat->GetRowing());
				rowingCooldown = 0.5f;
			}
		}
	}

	if (inputHandler->IsKeyDown(ONE))
	{
		if (fishingStateCooldown <= 0.0f)
		{
			if (fishing == true)
			{
				fishing = false;
				rod->SetRenderEnabled(false);
				rod->SetUpdateEnabled(false);
				fishingStateCooldown = 0.5f;
			}
			else if (fishing == false && playerState == SAILING)
			{
				fishing = true;
				rod->SetRenderEnabled(true);
				rod->SetUpdateEnabled(true);
				fishingStateCooldown = 0.5f;
			}
		}
	}

	if (fishing)
	{
		if (inputHandler->IsMouseDown(M_LEFT))
		{
			if (rod->GetRodAniState() == NO_ANI)
			{
				rod->Cast();
			}
			else if (rod->GetRodAniState() == WAITING)
			{
				rod->Reel();
			}
			else if (rod->GetRodAniState() == BITE)
			{
				rod->Reel();

				Camera* cam = renderManager->GetPlayerCamera();
				glm::vec3 fishPos = glm::vec3(cam->GetPos().x + cam->GetForwardVec().x * 20.0f, -5.0f, cam->GetPos().x * cam->GetForwardVec().z * 20.0f);
				fish->Spawn(fishPos, glm::normalize(fishPos - cam->GetPos()));
			}
		}

	}

	if (inputHandler->IsKeyDown(UP))
	{
		rod->SetPosition(*rod->GetPosition() + glm::vec3(0, 0, -dt));
	}

}

void SailingState::UpdateTimers(float dt)
{
	if (boatmodeCooldown >= 0)
	{
		boatmodeCooldown -= dt;
	}

	if (anchorCooldown >= 0)
	{
		anchorCooldown -= dt;
	}
		
	if (rowingCooldown >= 0)
	{
		rowingCooldown -= dt;
	}
	
	if (windChangeCooldown >= 0)
	{
		windChangeCooldown -= dt;
	}
	
	if (fishingStateCooldown >= 0)
	{
		fishingStateCooldown -= dt;
	}

}

void SailingState::CalcWindArrow()
{
	glm::vec2 cam = glm::normalize(glm::vec2(renderManager->GetPlayerCamera()->GetForwardVec().x, renderManager->GetPlayerCamera()->GetForwardVec().z));

	glm::vec2 wind = glm::vec2(windDirection.x, windDirection.z);

	float angle = glm::acos((dot(cam, wind)));

	if (glm::dot(glm::normalize(glm::vec2(renderManager->GetPlayerCamera()->right.x, renderManager->GetPlayerCamera()->right.z)), wind) < 0)
	{
		angle = -angle;
	}

	windIcon->SetRotation(glm::vec3(0, 0, angle));
}

void SailingState::UpdateBoatUI()
{
	CalcWindArrow();

	if (!boat->GetRowing())
	{
		// Turn the float speed into a string with two decimal places
		float speed = boat->GetSpeed();
		std::stringstream stream;
		stream << std::fixed << std::setprecision(2) << speed;
		std::string string = stream.str();

		std::string string2 = "speed " + string;

		speedUi->ChangeString(string2);

		renderManager->GetPlayerCamera()->SetPos(*boat->GetPosition() + glm::vec3(0, 4, 0));
	}
	else
	{
		// If the player is rowing
		speedUi->ChangeString("rowing");
		renderManager->GetPlayerCamera()->SetPos(*boat->GetPosition() + glm::vec3(0, 4, 0));
	}

}

void SailingState::ChangeWindDirection()
{
	// Pick a random direction and rotate the desired wind direction
	int r = rand() % 628;
	float angle = (r - 314) / 1000.0f;

	glm::mat3 rotMat = glm::mat3(	cos(angle), 0, sin(angle),
									0, 1, 0,
									-sin(angle), 0, cos(angle));

	desWindDirection = rotMat * windDirection;

	windChangeCooldown = windChangeCooldownMax;
}

void SailingState::UpdateWindDirection()
{
	// Rotate the wind direction to the desired wind direction over time with
	// a weighted truncated sum

	float weight = windChangeCooldown / windChangeCooldownMax;

	// Weighted truncated sum
	windDirection = (windDirection * weight) + (desWindDirection * (1 - weight));

	boat->SetWindDirection(windDirection);
}

void SailingState::UpdatePlayerMovement(float dt)
{
	glm::vec3 newPos;

	switch (playerState)
	{
	case FALLING:

		// If the player is falling then make them move down
		playerVel.y -= 1 * dt;

		// Make the player swim if they are at the water height
		if (renderManager->GetPlayerCamera()->GetPos().y <= water->GetWaterHeightAt(glm::vec2(renderManager->GetPlayerCamera()->GetPos().x, renderManager->GetPlayerCamera()->GetPos().z)));
		{
			playerState = SWIMMING;
		}

		break;

	case SWIMMING:

		playerVel.y = 0.0f;
		playerVel *= 0.9f;

		// If the player is swimming them make them float on top of the water
		newPos = glm::vec3(renderManager->GetPlayerCamera()->GetPos().x, 0, renderManager->GetPlayerCamera()->GetPos().z);
		newPos = glm::vec3(newPos.x, water->GetWaterHeightAt(glm::vec2(newPos.x, newPos.z)) + 1.0f, newPos.z);
		renderManager->GetPlayerCamera()->SetPos(newPos);

		break;

	case WALKING:

		UpdatePlayerWalkingHeight(island, dt);
		playerVel *= 0.9f;

		break;

	case FREECAM:

		playerVel = glm::vec3(0,0,0);

		break;

	default:
		break;
	}

	// Move the camera
	renderManager->GetPlayerCamera()->SetPos(renderManager->GetPlayerCamera()->GetPos() + playerVel);
}

void SailingState::UpdatePlayerWalkingHeight(Island* terrain, float dt)
{
	Camera* camera = renderManager->GetPlayerCamera();
	// Find the heights of the terrain
	float posX = camera->GetPos().x - terrain->GetPosition()->x;
	float posZ = camera->GetPos().z - terrain->GetPosition()->z;

	int quadX = (int)posX;
	int quadZ = (int)posZ;

	float quadOffsetX = posX - quadX;
	float quadOffsetZ = posZ - quadZ;

	// Get the heights of the 4 corners of the quads

	glm::vec4 quadHeights = glm::vec4(
		terrain->GetTerrainHeightAt(quadX, quadZ),
		terrain->GetTerrainHeightAt(quadX + 1, quadZ),
		terrain->GetTerrainHeightAt(quadX, quadZ + 1),
		terrain->GetTerrainHeightAt(quadX + 1, quadZ + 1));

	float xDelta;
	float zDelta;
	float heighty;

	if (quadOffsetX + quadOffsetZ < 1)
	{
		xDelta = quadHeights.x - quadHeights.y;

		zDelta = quadHeights.x - quadHeights.z;

		heighty = ((xDelta * quadOffsetX) + quadHeights.x + (zDelta * quadOffsetZ) + quadHeights.x) / 2;
	}
	else
	{
		xDelta = quadHeights.a - quadHeights.z;

		zDelta = quadHeights.a - quadHeights.y;

		heighty = ((xDelta * quadOffsetX) + quadHeights.x + (zDelta * quadOffsetZ) + quadHeights.x) / 2;
	}

	float slideX = 0, slideZ = 0;
	// Calculate hill sliding with normals
	if (glm::normalize(terrain->GetNormalAt(quadX, quadZ)).y < 0.8)
	{
		slideX = terrain->GetNormalAt(quadX, quadZ).x;
		slideZ = terrain->GetNormalAt(quadX, quadZ).z;
	}

	// Set the height of the camera (move up if under terrain, move down with gravity)
	if (camera->GetPos().y < heighty + 0.9)
	{
		//jumping = false;
		playerVel.y += playerSpeed * dt;
	}
	else if (camera->GetPos().y > heighty + 1.1)
	{
		playerVel.y -= playerSpeed * dt;
	}

	playerVel += glm::vec3(slideX * dt, 0, slideZ * dt);

}

void SailingState::Cleanup()
{
	stateMachine = nullptr;
	inputHandler = nullptr;
	renderManager = nullptr;
	runtimeManager = nullptr;
	resourceManager = nullptr;
	objectManager = nullptr;
	optionManager = nullptr;

	objectManager->RemoveObject(sun);
	sun = nullptr;

	objectManager->RemoveObject(water);
	water = nullptr;

	objectManager->RemoveObject(boat);
	boat = nullptr;

	objectManager->RemoveObject(island);
	island = nullptr;

	objectManager->RemoveObject(speedUi);
	speedUi = nullptr;

	objectManager->RemoveObject(exitUi);
	exitUi = nullptr;

	objectManager->RemoveObject(rowingUi);
	rowingUi = nullptr;

	objectManager->RemoveObject(anchorUi);
	anchorUi = nullptr;

	objectManager->RemoveObject(boatPrompt);
	boatPrompt = nullptr;

	objectManager->RemoveObject(scoreUi);
	scoreUi = nullptr;

	objectManager->RemoveObject(windIcon);
	windIcon = nullptr;

	objectManager->RemoveObject(rod);
	rod = nullptr;

	objectManager->RemoveObject(fish);
	fish = nullptr;
}

void SailingState::SaveGame()
{
	std::ofstream outputFile("..\\res\\save.txt");
	if (outputFile.is_open())
	{
		outputFile << std::to_string(renderManager->GetPlayerCamera()->GetPos().x) << '\n' << std::to_string(renderManager->GetPlayerCamera()->GetPos().y) << '\n' << std::to_string(renderManager->GetPlayerCamera()->GetPos().z) << '\n';
		outputFile << std::to_string(playerState) << '\n';
		outputFile << std::to_string(sun->GetCounter()) << '\n';
		outputFile << std::to_string(boat->GetPosition()->x) << '\n' << std::to_string(boat->GetPosition()->y) << '\n' << std::to_string(boat->GetPosition()->z) << '\n';
		outputFile << std::to_string(score);
	}

	outputFile.close();
	saved = true;
}

void SailingState::LoadGame()
{
	float data[9];
	std::ifstream inputFile("..\\res\\save.txt");
	if (inputFile.good())
	{
		int n = 0;
		std::string str;
		while (std::getline(inputFile, str))
		{
			data[n] = std::stof(str);
			n++;
			std::cout << str << '\n';
		}
		inputFile.close();

		renderManager->GetPlayerCamera()->SetPos(glm::vec3(data[0], data[1], data[2]));
		playerState = (PLAYERSTATE)data[3];
		sun->SetCounter(data[4]);
		boat->SetPosition(glm::vec3(data[5], data[6], data[7]));
		score = (int)data[9];

		if (playerState == SAILING)
		{
			speedUi->SetRenderEnabled(true);
			exitUi->SetRenderEnabled(true);
			rowingUi->SetRenderEnabled(true);
			anchorUi->SetRenderEnabled(true);

			windIcon->SetRenderEnabled(true);
			windIcon->SetUpdateEnabled(true);

			playerVel = glm::vec3(0, 0, 0);
		}
	}
	else
	{
		std::cerr << "..\\res\\save.txt" << " invalid" << '\n';
	}

}