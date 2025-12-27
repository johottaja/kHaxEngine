#include <iostream>
#include <string>
#include"kHaxEngine.h"

int main()
{
	kHaxEngine* engine = new kHaxEngine();

	if (!engine->Initialize())
		return 1;

	Aimbot* aimbot = new Aimbot(engine->memoryManager, engine->GetCustomHackConfig("aimbot"));
	//engine->hackManager->AddUpdateHack(aimbot);

	engine->Run();

	std::cout << "end of main reached" << std::endl;

	return 0;
}