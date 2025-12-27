#include "kHaxEngine.h"

kHaxEngine::kHaxEngine()
{
	windowName = "";
	mode = "";
	processHandle = NULL;
	processID = 0;

	customHackConfigs = std::vector<std::pair<std::string, json>>();
	ProgramRunning = false;
}

kHaxEngine::~kHaxEngine()
{
}

void kHaxEngine::Run()
{
	HackThread hacks = HackThread(hackManager, &ProgramRunning);
	std::thread hackThread(&HackThread::Run, &hacks);

	TerminalThread terminal = TerminalThread(memoryManager, hackManager, &ProgramRunning);
	std::thread terminalThread(&TerminalThread::Run, &terminal);

	hackThread.join();
	terminalThread.join();

	Sleep(10000);
}

bool kHaxEngine::Initialize()
{
	std::string configFilePath = "games/assaultcube/assaultcube.json";

	json parsedConfig = parseConfigFile(configFilePath);
	
	std::string windowName = parsedConfig["window-name"].get<std::string>();
	std::string mode = parsedConfig["mode"].get<std::string>();

	this->windowName = windowName;
	this->mode = mode;

	if (!Attach())
		return false;

	memoryManager = new MemoryManager(&processHandle, processID);
	memoryManager->InitializeModules();

	hackManager = new HackManager(memoryManager);

	//PARSE FREEZE HACKS
	for (json::iterator it = parsedConfig["freeze-hacks"].begin(); it != parsedConfig["freeze-hacks"].end(); ++it)
	{
		std::vector<std::string> identifiers = (*it)["identifiers"].get<std::vector<std::string>>();
		std::string moduleName = (*it)["module"].get<std::string>();
		uint64_t baseOffset = std::stoull((*it)["base-offset"].get<std::string>(), 0, 16);
		std::vector<std::string> pointerPath = (*it)["pointer-path"].get<std::vector<std::string>>();
		std::string type = (*it)["type"].get<std::string>();
		std::string targetValue = (*it)["target-value"].get<std::string>();

		std::vector<uint64_t> pointerPathParsed = parseHexArray(pointerPath);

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

		//TODO: get module in constructor
		FreezeHack* freezeHack = new FreezeHack(memoryManager, identifiers, typeParsed, memoryManager->GetModule(moduleName) + baseOffset, pointerPathParsed, targetValue);
		hackManager->AddUpdateHack(freezeHack);
	}

	//PARSE PATCH HACKS
	for (json::iterator it = parsedConfig["patch-hacks"].begin(); it != parsedConfig["patch-hacks"].end(); ++it)
	{
		std::vector<std::string> identifiers = (*it)["identifiers"].get<std::vector<std::string>>();
		std::string moduleName = (*it)["module"].get<std::string>();
		uint64_t baseOffset = std::stoull((*it)["base-offset"].get<std::string>(), 0, 16);
		std::vector<std::string> originalBytes = (*it)["original-bytes"].get<std::vector<std::string>>();
		std::vector<std::string> replaceBytes = (*it)["replace-bytes"].get<std::vector<std::string>>();

		std::vector<uint64_t> originalBytesParsed = parseHexArray(originalBytes);
		std::vector<uint64_t> replaceBytesParsed = parseHexArray(replaceBytes);

		//TODO: get module in constructor
		PatchHack* patchHack = new PatchHack(memoryManager, identifiers, memoryManager->GetModule(moduleName) + baseOffset, originalBytesParsed, replaceBytesParsed);
		hackManager->AddNonUpdateHack(patchHack);
	}

	//PARSE CUSTOM HACKS
	for (auto& el : parsedConfig["custom-hacks"].items()) {
		std::pair<std::string, json> config = std::pair<std::string, json>(el.key(), el.value());
		customHackConfigs.push_back(config);
	}
	return true;
}

bool kHaxEngine::Attach()
{
	HWND hwnd = FindWindowA(NULL, windowName.c_str());
	if (hwnd == NULL)
	{
		std::cout << "error: Couldn't find window with the name \"" << windowName << "\"" << std::endl;
		return false;
	}

	GetWindowThreadProcessId(hwnd, &processID);

	processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processID);

	if (processHandle == NULL)
	{
		std::cout << "error: Couldn't open process with all access" << std::endl;
		return false;
	}
	//std::cout << windowName << std::endl;
	//std::cout << "Program succesfully hooked!" << std::endl;
	ProgramRunning = true;
	return true;
}

json kHaxEngine::parseConfigFile(std::string fileName)
{
	std::ifstream configFile(fileName);
	std::string content((std::istreambuf_iterator<char>(configFile)),
		(std::istreambuf_iterator<char>()));

	json j = json::parse(content);
	return j;
}

std::vector<uint64_t> kHaxEngine::parseHexArray(std::vector<std::string> input)
{
	std::vector<uint64_t> parsed;
	for (std::string element : input)
	{
		parsed.push_back(std::stoull(element, 0, 16));
	}
	return parsed;
}

json kHaxEngine::GetCustomHackConfig(std::string identifier)
{
	for (std::pair<std::string, json> config : customHackConfigs) 
	{
		if (config.first == identifier)
		{
			return config.second;
		}
	}
	return json({});
}