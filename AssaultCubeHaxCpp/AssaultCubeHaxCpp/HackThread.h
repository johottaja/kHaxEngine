#include "HackManager.h"
#include "stdafx.h"

#pragma once

class HackThread
{
public:
	HackThread(HackManager* hackManager, bool* running);
	~HackThread();

	void Run();
	
	HackManager* hackManager;

private:
	bool* running;
};

