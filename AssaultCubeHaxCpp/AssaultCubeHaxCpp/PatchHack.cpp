#include "PatchHack.h"



PatchHack::PatchHack(MemoryManager* memoryManager, std::vector<std::string> identifiers, uint64_t address, std::vector<uint64_t> originalBytes, std::vector<uint64_t> replaceBytes)
{
	this->memoryManager = memoryManager;
	this->identifiers = identifiers;
	this->address = address;
	this->originalBytes = originalBytes;
	this->replaceBytes = replaceBytes;

	Enable();
}


PatchHack::~PatchHack()
{
}

void PatchHack::Enable()
{
	memoryManager->Patch(address, replaceBytes);
}

void PatchHack::Disable()
{
	memoryManager->Patch(address, originalBytes);
}