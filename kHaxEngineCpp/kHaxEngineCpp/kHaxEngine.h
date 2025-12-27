#pragma once

#include "HackThread.h"
#include "TerminalThread.h"
#include "MemoryManager.h"
#include "ModuleManager.h"
#include "HackManager.h"
#include "Parser.h"
#include "stdafx.h"

class kHaxEngine
{
public:
	kHaxEngine();
	~kHaxEngine();

	MemoryManager* memoryManager;
	ModuleManager* moduleManager;
	HackManager* hackManager;

	void Run();
	bool Init();

	json GetManifest(std::string fileName);

	bool Attach();

private:
	std::string windowName;
	std::string mode;
	HANDLE processHandle;
	DWORD processID;
};

