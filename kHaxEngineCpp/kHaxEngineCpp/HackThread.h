#pragma once

#include "HackManager.h"
#include "stdafx.h"

class HackThread
{
public:
	HackThread(HackManager* hackManager);
	HackThread();
	~HackThread();

	void Run();
	void Quit();
	
	HackManager* hackManager;

private:
	bool running;
};

