#pragma once

#include "stdafx.h"
#include "MemoryManager.h"
#include "HackManager.h"
#include "ModuleManager.h"
#include "FreezeHack.h"
#include "PatchHack.h"

class Parser
{
public:
	static void Initialize(ModuleManager* moduleManager, HackManager* hackManager, MemoryManager* memoryManager);
	static bool Parse(json manifset);

private:
	Parser();
	~Parser();

	static void ParseModules(json modules);
	static void ParseFreezeHacks(json freezeHacks);
	static void ParsePatchHacks(json patchHacks);

	static bool Validate(json section, std::vector<std::string> requiredEntries);

	static std::vector<uint64_t> ParseHexArray(std::vector<std::string> rawBytes);
	static std::vector<uint16_t> ToByteArray(std::vector<uint64_t> bytes);

	static ModuleManager* moduleManager;
	static HackManager* hackManager;
	static MemoryManager* memoryManager;

	static std::vector<std::string> freezeHacksValidation;
	static std::vector<std::string> patchHacksValidation;
};

