#pragma once

#include "HackManager.h"
#include "stdafx.h"

class TerminalThread
{
public:
	TerminalThread(HackManager* hackManager);
	TerminalThread();
	~TerminalThread();
	
	void Run();

	HackManager* hackManager;

private:
	bool running;
};
