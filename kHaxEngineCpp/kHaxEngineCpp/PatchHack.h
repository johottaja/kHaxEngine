#pragma once

#include "Hack.h"
#include "stdafx.h"

class PatchHack : public Hack
{
public:
	PatchHack(MemoryManager* memoryManager, std::vector<std::string> identifers, uint64_t address, std::vector<uint16_t> originalBytes, std::vector<uint16_t> replaceBytes);
	~PatchHack();

	void Info();
	void Enable();
	void Disable();
	void CustomCommand(std::vector<std::string> args);

protected:
	uint64_t address;
	std::vector<uint16_t> originalBytes;
	std::vector<uint16_t> replaceBytes;
};

