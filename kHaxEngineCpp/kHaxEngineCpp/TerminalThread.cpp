#include "TerminalThread.h"

TerminalThread::TerminalThread(HackManager* hackManager)
{
	this->hackManager = hackManager;
	this->running = true;
}

TerminalThread::TerminalThread()
{

}

TerminalThread::~TerminalThread()
{
}

void TerminalThread::Run()
{
	//std::cout << "TerminalThread started!" << std::endl;
	while (running)
	{
		std::cout << "$ ";

		std::string input;
		std::getline(std::cin, input);

		std::transform(input.begin(), input.end(), input.begin(), ::tolower);

		std::vector<std::string> tokens;
		boost::split(tokens, input, boost::is_any_of(" "));

		if (tokens.size() == 0)
		{
			continue;
		}

		//TODO: INPUT VALIDATION
		if (tokens[0] == "quit")
		{
			return;
		}
		else if (tokens[0] == "list")
		{
			hackManager->List();
			continue;
		}
		
		Hack* hack = hackManager->Get(tokens[0]);

		if (hack == nullptr)
		{
			std::cout << "no hack found with \"" << tokens[0] << "\"" << std::endl;
			continue;
		}

		std::string command = tokens[1];

		if (command == "info")
		{
			hack->Info();
		}
		else if (command == "enable")
		{
			hack->Enable();
		}
		else if (command == "disable")
		{
			hack->Disable();
		}
		else
		{
			std::vector<std::string> args;
			for (int i = 1; i < tokens.size(); i++)
			{
				args.push_back(tokens[i]);
			}
			hack->CustomCommand(args);
		}
	}
	//std::cout << "TerminalThread stopped!" << std::endl;
}