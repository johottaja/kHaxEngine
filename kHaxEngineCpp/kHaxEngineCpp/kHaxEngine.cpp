#include "kHaxEngine.h"

kHaxEngine::kHaxEngine()
{
}

kHaxEngine::~kHaxEngine()
{
}

void kHaxEngine::Run()
{
	HackThread hacks = HackThread(hackManager);
	std::thread hackThread(&HackThread::Run, &hacks);

	TerminalThread terminal = TerminalThread(hackManager);
	std::thread terminalThread(&TerminalThread::Run, &terminal);

	terminalThread.join();
	hacks.Quit();

	std::cout << "Program will close automatically in 5 seconds" << std::endl;
	Sleep(5000);

	hackThread.join();
}

bool kHaxEngine::Init()
{
	std::string manifestPath = "manifest.json";

	json manifest = GetManifest(manifestPath);
	if (manifest == NULL)
	{
		std::cout << "error: Manifest is empty or not found" << std::endl;
		return false;
	}
	
	if (!manifest.contains("window-name"))
	{
		std::cout << "error: Manifest must containe \"window-name\"" << std::endl;
		return false;
	}

	if (!manifest.contains("mode"))
	{
		std::cout << "error: Manifest must contain \"mode\"" << std::endl;
		return false;
	}

	std::string windowName = manifest["window-name"].get<std::string>();
	std::string mode = manifest["mode"].get<std::string>();

	this->windowName = windowName;
	this->mode = mode;

	if (!Attach())
	{
		std::cout << "error: Something went wrong while Attaching kHaxEngine" << std::endl;
		return false;
	}

	memoryManager = new MemoryManager(&processHandle, processID);

	moduleManager = new ModuleManager(memoryManager);

	hackManager = new HackManager(memoryManager);

	Parser::Initialize(moduleManager, hackManager, memoryManager);

	
	if (!Parser::Parse(manifest))
	{
		std::cout << "error: Something went wrong while Parsing the manifest" << std::endl;
		return false;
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
	return true;
}

json kHaxEngine::GetManifest(std::string fileName)
{
	std::ifstream manifestFile(fileName);
	std::string content((std::istreambuf_iterator<char>(manifestFile)),
		(std::istreambuf_iterator<char>()));

	if (content == "")
	{
		return NULL;
	}

	json j = json::parse(content);
	return j;
}