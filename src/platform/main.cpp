#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <string>

#include <imgui.h>
#include <rlImGui.h>
#include <cmath>

#include <gameMain.h>


#define WindowWidth 800
#define windowHeight 450



int main(void)
{
	
	
	#if PRODUCTION_BUILD == 1
		SetTraceLogLevel(LOG_NONE); // no log ouput if production build is on
	#endif


	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(WindowWidth, windowHeight, "SandBox Craft");
	SetExitKey(KEY_ESCAPE);
	SetTargetFPS(45);
	


#pragma region variables
	
	
	//system
	
	
	

	//character camera
	Vector3 camForward = {0,0,0};
	float timer = 0.0f;
	Camera3D camera = { 0 };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
	float cameraDistance = 2.0f;
	float sensitivity = 0.005f;
	float yaw = 0.0f;
	float pitch = 0.3f;
	float targetZ = 0.0f;
	float targetY = 1.0f; 


	
	//character variables 
	Vector3 playerPos = {0,0,-10};
	Vector3 playerLastPos = {playerPos.x, playerPos.y, playerPos.z};
	std::string state = "idle"; 
	float playerYaw = 0.0f;
	float yVelocity = 0.0f;
	const float groundY = 0.0f;
	float gravity = 24.0f;
	
	

	//models
    Model character = LoadModel(RESOURCES_PATH "3D/scene.gltf");
	Model fountain = LoadModel(RESOURCES_PATH "3D/fountain.glb");
	Model NPC = LoadModel(RESOURCES_PATH "3D/Barbarian.glb");
	Model Ragdoll = LoadModel(RESOURCES_PATH "3D/Fbx/Template.fbx");
	int  animCount = 0;
	ModelAnimation *deathAnimation = LoadModelAnimations(RESOURCES_PATH "3D/animation.glb", &animCount);
	int frame = 0;
	int animIndex = 0;
	

	//ImGui
	rlImGuiSetup(true);
	ImGuiIO &io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	io.FontGlobalScale = 2.5;
	float col = 0.0f;
	bool p_open = NULL;



	// testing
	float multiplier = 0.0f;



#pragma endregion

	
	
	if (!initGame())
	{
		return 0;
	}

	while (!WindowShouldClose())
	{

		


	BeginDrawing();
		ClearBackground(BLACK);

		
//(TextFormat("Name: %s", name.c_str()) for strings
//(TextFormat("Score: %d", score) for integers
//(TextFormat("x: %.2f", playerPos.x) for floats


		rlImGuiBegin();
		ImGui::Begin("Tools", &p_open);
		ImGui::Text(TextFormat("x: %.2f", playerPos.x), 20, 20, 10, RAYWHITE);
		ImGui::Text(TextFormat("y: %.2f", playerPos.y), 20, 30, 10, RAYWHITE);
		ImGui::Text(TextFormat("z: %.2f", playerPos.z), 20, 40, 10, RAYWHITE);
		ImGui::Text((TextFormat("Player state: %s", state.c_str())), 20, 50, 10, RAYWHITE);
		
		ImGui::SliderFloat("gravity", &gravity, 0.1f, 100.0f, "%.2f");
		ImGui::SliderFloat("look sensitivity", &sensitivity, 0.0001f, 0.01f, "%.5f");



		ImGui::End();
		rlImGuiEnd();


		float deltaTime = GetFrameTime();

#pragma region input 

			float forwardInput =
    (IsKeyDown(KEY_W) ? 1.0f : 0.0f) -
    (IsKeyDown(KEY_S) ? 1.0f : 0.0f);

			float sideInput =
    (IsKeyDown(KEY_D) ? 1.0f : 0.0f) -
    (IsKeyDown(KEY_A) ? 1.0f : 0.0f);


	// Forward is (-sin(yaw), cos(yaw)); right is (cos(yaw), sin(yaw))
	float moveX = -sinf(yaw) * forwardInput - cosf(yaw) * sideInput;
	float moveZ =  cosf(yaw) * forwardInput - sinf(yaw) * sideInput;
	float length = sqrtf(moveX * moveX + moveZ * moveZ);

	if (length > 0.001f)
	{
    moveX /= length;  // Prevent diagonal movement from being faster
    moveZ /= length;
    playerPos.x += moveX * 5.0f * deltaTime;
    playerPos.z += moveZ * 5.0f * deltaTime;
	animIndex = 9;
	}
	else animIndex = 8;

		if (IsKeyDown(KEY_W)) playerYaw = atan2f(-sin(yaw), cosf(yaw)) * RAD2DEG;


		if (IsKeyDown(KEY_R)) multiplier += 250 * deltaTime;
		if (IsKeyDown(KEY_T)) multiplier -= 250 * deltaTime;

		if (IsKeyPressed(KEY_F11))ToggleFullscreen();



		//jumping mechanics
		if (IsKeyDown(KEY_SPACE) && playerPos.y == groundY) yVelocity = 8.0f;
		yVelocity -= gravity * GetFrameTime();

		playerPos.y += yVelocity * GetFrameTime();
 
		if (playerPos.y < groundY) {playerPos.y = groundY; yVelocity = 0.0f;}


		Vector2 mouseDelta = GetMouseDelta();

		if ((IsMouseButtonDown(MOUSE_BUTTON_RIGHT)))
		{
			yaw += mouseDelta.x * sensitivity;
			pitch += mouseDelta.y * sensitivity;
			pitch = Clamp(pitch, -0.4f, 0.9f);
			DisableCursor();

		}

		if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))EnableCursor();

		
		

	
#pragma endregion
		
#pragma region camera/timer


		cameraDistance -= GetMouseWheelMove(); // scroll up = zoom in
		

		if (cameraDistance < 1.0f) {cameraDistance = 1.0f;}; // zoom in/out ranges
		if (cameraDistance > 7.0f) cameraDistance = 7.0f;


		camera.target = { 
			playerPos.x, 
			playerPos.y + targetY, 
			playerPos.z + targetZ 
		};

		camera.position = {
			camera.target.x + sinf(yaw) * cosf(pitch) * cameraDistance,
    		camera.target.y + sinf(pitch) * cameraDistance,
   			camera.target.z - cosf(yaw) * cosf(pitch) * cameraDistance
					};
		

		Vector3 camForward = {
    		camera.target.x - camera.position.x,
   			0.0f,
   			 camera.target.z - camera.position.z
			};
		camForward = Vector3Normalize(camForward);



		timer += GetFrameTime(); // zoom counter
		
    	while (timer >= 1.0f) 
			{
        timer -= 1.0f;
		

		std:: cout <<"\nzoom: "<< cameraDistance <<"\n\n";
		
		if (playerLastPos.x != playerPos.x || playerLastPos.z != playerPos.z )
		{state = "walking";}

		else {state = "idle";}

			}

		playerLastPos.x = playerPos.x;
		playerLastPos.y = playerPos.y;
		playerLastPos.z = playerPos.z;

#pragma endregion


#pragma region models/drawing

		

		BeginMode3D(camera);
        DrawModelEx(character, { playerPos.x, playerPos.y, playerPos.z },{0.0f,1.0f,0.0f}, playerYaw, {1.0f, 1.0f, 1.0f},WHITE);
		//DrawModel(ground, {0,0,0}, 1.0f, WHITE);
		DrawModel(fountain, {0,0,20}, 0.2f , WHITE); // 1.0f * multiplier
		

		
		
			

		
		DrawLine3D({-100, 0, 0}, {100, 0, 0}, RED); // x 
		DrawLine3D({0, -100, 0}, {0, 100, 0}, GREEN); // y
		DrawLine3D({0, 0, -100}, {0, 0, 100}, BLUE); // z

		DrawGrid(60, 1.0f);


        //DrawGrid(10, 1.0f);
        EndMode3D();

#pragma endregion


		if (!updateGame())
		{
			CloseWindow();
		}




		EndDrawing();


	}

	
	

	CloseWindow();
	
	


	return 0;
}



