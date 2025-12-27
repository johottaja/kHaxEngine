#include "Hack.h"

Hack::Hack()
{
}


Hack::~Hack()
{
}

void Hack::Update()
{
	std::cout << "unhandled hack update" << std::endl;
}

void Hack::Info()
{
	std::cout << "unhandled hack info" << std::endl;
}

void Hack::Enable()
{
	std::cout << "unhandled hack enable" << std::endl;
}

void Hack::Disable()
{
	std::cout << "unhandled hack disable" << std::endl;
}

void Hack::CustomCommand(std::vector<std::string> args)
{
	std::cout << "unhandled hack custom command" << std::endl;
}