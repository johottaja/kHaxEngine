#include "Hack.h"
#include "stdafx.h"

#pragma once

class PatchHack : public Hack
{
public:
	PatchHack(MemoryManager* memoryManager, std::vector<std::string> identifers, uint64_t address, std::vector<uint64_t> originalBytes, std::vector<uint64_t> replaceBytes);
	~PatchHack();

	void Enable();
	void Disable();

protected:
	uint64_t address;
	std::vector<uint64_t> originalBytes;
	std::vector<uint64_t> replaceBytes;
};

