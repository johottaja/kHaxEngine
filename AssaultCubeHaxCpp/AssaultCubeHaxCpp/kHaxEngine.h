#include "HackThread.h"
#include "TerminalThread.h"
#include "MemoryManager.h"
#include "HackManager.h"
#include "Parser.h"
#include "stdafx.h"

#pragma once

using json = nlohmann::json;

class kHaxEngine
{
public:
	kHaxEngine();
	~kHaxEngine();

	MemoryManager* memoryManager; //TODO: make private
	HackManager* hackManager;

	void Run();
	bool Initialize();
	json GetCustomHackConfig(std::string identifier);

	std::vector<uint64_t> parseHexArray(std::vector<std::string> input);

	bool ProgramRunning;

	bool Attach();

private:
	json parseConfigFile(std::string fileName);

	std::string windowName;
	std::string mode;
	HANDLE processHandle;
	DWORD processID;

	std::vector<std::pair<std::string, json>> customHackConfigs;
};

