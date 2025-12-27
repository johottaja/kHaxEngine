#include <iostream>
#include <string>
#include "kHaxEngine.h"

int main()
{
	kHaxEngine* engine = new kHaxEngine();

	if (engine->Init())
	{
		engine->Run();
	}
	else
	{
		std::cout << "Program will close automatically in 5 seconds" << std::endl;
		Sleep(5000);
	}

	return 0;
}