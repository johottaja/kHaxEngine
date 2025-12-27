#include "MemoryManager.h"
#include "HackManager.h"
#include "stdafx.h"

#pragma once

class TerminalThread
{
public:
	TerminalThread(MemoryManager* memoryManager, HackManager* hackManager, bool* running);
	~TerminalThread();
	
	void Run();
	

	MemoryManager* memoryManager; // TODO: Make private??
	HackManager* hackManager;

private:
	bool* running;

	std::vector<std::string> stringToTokens(std::string input);
};

