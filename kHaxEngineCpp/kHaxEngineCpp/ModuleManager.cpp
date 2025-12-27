#include "ModuleManager.h"

ModuleManager::ModuleManager(MemoryManager* memoryManager)
{
	this->memoryManager = memoryManager;
	this->moduleArray = std::map<std::string, uint64_t>();
}

ModuleManager::~ModuleManager()
{

}

void ModuleManager::DefineModule(std::string identifier, std::string moduleName, DWORD processID)
{
	uint64_t baseAddress = GetModuleBaseAddress(moduleName, processID);
	if (baseAddress == 0)
	{
		std::cout << moduleName << " Module not found" <<  std::endl;
		return;
	}
	moduleArray[identifier] = baseAddress;
}

uint64_t ModuleManager::GetModule(std::string identifier)
{
	return moduleArray[identifier];
}

uint64_t ModuleManager::GetModuleBaseAddress(std::string moduleName, DWORD processID)
{
	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, processID);
	MODULEENTRY32 moduleEntry;
	moduleEntry.dwSize = sizeof(MODULEENTRY32);
	if (Module32First(snapshot, &moduleEntry) == TRUE)
	{
		do 
		{
			if (moduleEntry.szModule == moduleName)
			{
				return (uint64_t)moduleEntry.modBaseAddr;
			}
		} while (Module32Next(snapshot, &moduleEntry) == TRUE);
 	}

	return 0;
}