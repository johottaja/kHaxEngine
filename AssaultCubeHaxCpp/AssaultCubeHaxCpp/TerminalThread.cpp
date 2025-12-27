#include "TerminalThread.h"

TerminalThread::TerminalThread(MemoryManager* memoryManager, HackManager* hackManager, bool* running)
{
	this->memoryManager = memoryManager;
	this->hackManager = hackManager;
	this->running = running;
}


TerminalThread::~TerminalThread()
{
}

void TerminalThread::Run()
{
	//std::cout << "TerminalThread started!" << std::endl;
	std::string input;
	std::vector<std::string> tokens;

	while (running)
	{
		std::cout << "$ ";
		std::getline(std::cin, input);

		tokens = stringToTokens(input);
		
		
	}
	//std::cout << "TerminalThread stopped!" << std::endl;
}

std::vector<std::string> TerminalThread::stringToTokens(std::string input)
{
	std::vector<std::string> tokens;
	std::string token;

	for (char c : input)
	{
		if (c == ' ')
		{
			if (token != "")
			{
				tokens.push_back(token);
				token = "";
			}
		}
		else
		{
			token += c;
		}
	}
	if (token != "")
		tokens.push_back(token);

	return tokens;
}