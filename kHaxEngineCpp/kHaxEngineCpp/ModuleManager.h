#pragma once

#include "MemoryManager.h"
#include "stdafx.h"

class ModuleManager
{
public:
	ModuleManager(MemoryManager* memoryManager);
	~ModuleManager();

	void DefineModule(std::string identifier, std::string moduleName, DWORD processID);
	uint64_t GetModule(std::string identifier);
private:
	MemoryManager* memoryManager;
	std::map<std::string, uint64_t> moduleArray;

	uint64_t GetModuleBaseAddress(std::string moduleName, DWORD processID);
};

