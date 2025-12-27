#include "Parser.h"

void Parser::Initialize(ModuleManager* _moduleManager, HackManager* _hackManager, MemoryManager* _memoryManager)
{
	moduleManager = _moduleManager;
	hackManager = _hackManager;
	memoryManager = _memoryManager;

}

bool Parser::Parse(json manifest)
{
	ParseModules(manifest["modules"]);

	ParseFreezeHacks(manifest["freeze-hacks"]);

	ParsePatchHacks(manifest["patch-hacks"]);

	return true;
}

void Parser::ParseModules(json modules)
{
	if (modules.empty())
	{
		return;
	}
	for (json::iterator it = modules.begin(); it != modules.end(); ++it)
	{
		std::string identifier = (*it)["identifier"].get<std::string>();
		std::string moduleName = (*it)["module-name"].get<std::string>();
		moduleManager->DefineModule(identifier, moduleName, memoryManager->GetProcessID());
	}
}

void Parser::ParseFreezeHacks(json freezeHacks)
{
	if (freezeHacks.empty())
	{
		return;
	}
	for (json::iterator it = freezeHacks.begin(); it != freezeHacks.end(); ++it)
	{
		if (!Validate((*it), freezeHacksValidation))
		{
			continue;
		}

		try
		{
			std::vector<std::string> identifiers = (*it)["identifiers"].get<std::vector<std::string>>();
			std::string moduleName = (*it)["module"].get<std::string>();
			uint64_t baseOffset = std::stoull((*it)["base-offset"].get<std::string>(), 0, 16);
			std::vector<std::string> pointerPath = (*it)["pointer-path"].get<std::vector<std::string>>();
			std::string type = (*it)["type"].get<std::string>();
			std::string targetValue = (*it)["target-value"].get<std::string>();

			std::vector<uint64_t> pointerPathParsed = ParseHexArray(pointerPath);

			using TYPES = FreezeHack::TYPES;

			TYPES typeParsed;

			std::transform(type.begin(), type.end(), type.begin(), ::toupper);

			if (type == "INT8")
			{
				typeParsed = TYPES::INT8;
			}
			else if (type == "INT16")
			{
				typeParsed = TYPES::INT16;
			}
			else if (type == "INT32")
			{
				typeParsed = TYPES::INT32;
			}
			else if (type == "INT64")
			{
				typeParsed = TYPES::INT64;
			}
			else if (type == "FLOAT")
			{
				typeParsed = TYPES::FLOAT;
			}
			else if (type == "DOUBLE")
			{
				typeParsed = TYPES::DOUBLE;
			}

			FreezeHack* freezeHack = new FreezeHack(memoryManager, identifiers, typeParsed, moduleManager->GetModule(moduleName) + baseOffset, pointerPathParsed, targetValue);
			hackManager->AddUpdateHack(freezeHack);
		}
		catch (std::exception e)
		{
			std::cout << "error: Something went wrong while parsing freeze hacks" << std::endl;
		}
	}
}

void Parser::ParsePatchHacks(json patchHacks)
{
	if (patchHacks.empty())
	{
		return;
	}
	for (json::iterator it = patchHacks.begin(); it != patchHacks.end(); ++it)
	{
		if (!Validate((*it), patchHacksValidation))
		{
			continue;
		}
		try
		{
			std::vector<std::string> identifiers = (*it)["identifiers"].get<std::vector<std::string>>();
			std::string moduleName = (*it)["module"].get<std::string>();
			uint64_t baseOffset = std::stoull((*it)["base-offset"].get<std::string>(), 0, 16);
			std::vector<std::string> originalBytes = (*it)["original-bytes"].get<std::vector<std::string>>();
			std::vector<std::string> replaceBytes = (*it)["replace-bytes"].get<std::vector<std::string>>();

			std::vector<uint16_t> originalBytesParsed = ToByteArray(ParseHexArray(originalBytes));
			std::vector<uint16_t> replaceBytesParsed = ToByteArray(ParseHexArray(replaceBytes));

			PatchHack* patchHack = new PatchHack(memoryManager, identifiers, moduleManager->GetModule(moduleName) + baseOffset, originalBytesParsed, replaceBytesParsed);
			hackManager->AddNonUpdateHack(patchHack);
		}
		catch (std::exception e)
		{
			std::cout << "error: Something went wrong while parsing patch hacks" << std::endl;
		}
	}
}

bool Parser::Validate(json section, std::vector<std::string> requiredEntries)
{
	for (std::string entry : requiredEntries)
	{
		if (!section.contains(entry))
		{
			std::cout << "Missing property \"" << entry << "\"" << std::endl;
			return false;
		}
	}
	return true;
}

std::vector<uint64_t> Parser::ParseHexArray(std::vector<std::string> rawBytes)
{
	std::vector<uint64_t> parsed;
	for (std::string element : rawBytes)
	{
		parsed.push_back(std::stoull(element, 0, 16));
	}
	return parsed;
}

std::vector<uint16_t> Parser::ToByteArray(std::vector<uint64_t> inputs)
{
	std::vector<uint16_t> bytes;
	for (uint64_t input : inputs)
	{
		bytes.push_back((uint16_t)input);
	}
	return bytes;
}

Parser::Parser()
{
}


Parser::~Parser()
{
}

ModuleManager* Parser::moduleManager = nullptr;
HackManager* Parser::hackManager = nullptr;
MemoryManager* Parser::memoryManager = nullptr;

std::vector<std::string> Parser::freezeHacksValidation = { "identifiers", "module", "base-offset", "pointer-path", "type", "target-value" };
std::vector<std::string> Parser::patchHacksValidation = { "identifiers", "module", "base-offset", "original-bytes", "replace-bytes" };