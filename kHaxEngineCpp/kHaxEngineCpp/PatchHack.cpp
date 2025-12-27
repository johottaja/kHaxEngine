#include "PatchHack.h"



PatchHack::PatchHack(MemoryManager* memoryManager, std::vector<std::string> identifiers, uint64_t address, std::vector<uint16_t> originalBytes, std::vector<uint16_t> replaceBytes)
{
	this->memoryManager = memoryManager;
	this->identifiers = identifiers;
	this->address = address;
	this->originalBytes = originalBytes;
	this->replaceBytes = replaceBytes;

	this->tag = "patch_hack";

	Enable();
}


PatchHack::~PatchHack()
{
}

void PrintByteArray(std::vector<uint16_t> bytes)
{
	for (uint16_t byte : bytes)
	{
		std::cout << "0x" << std::hex << std::uppercase << byte << " ";
	}
}

void PatchHack::Info()
{
	std::cout << identifiers[0] << std::endl;
	std::cout << "  Tag: " << tag << std::endl;

	std::cout << "  Identifiers: ";
	for (int i = 0; i < identifiers.size(); ++i)
	{
		std::cout << identifiers[i] << " ";
	}
	std::cout << std::endl << "  Address: 0x" << std::hex << std::uppercase << address << std::endl;
	std::cout << "  Original bytes: ";
	PrintByteArray(originalBytes);
	std::cout << std::endl << "  Replace bytes: ";
	PrintByteArray(replaceBytes);
	std::cout << std::endl;
}

void PatchHack::Enable()
{
	memoryManager->Patch(address, replaceBytes);
}

void PatchHack::Disable()
{
	memoryManager->Patch(address, originalBytes);
}

void PatchHack::CustomCommand(std::vector<std::string> args)
{
	std::cout << "unrecognized command" << std::endl;
}