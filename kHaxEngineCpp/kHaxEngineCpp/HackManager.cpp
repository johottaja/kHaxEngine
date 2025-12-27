#include "HackManager.h"

HackManager::HackManager(MemoryManager* memoryManager)
{
	this->memoryManager = memoryManager;
}


HackManager::~HackManager()
{
}

void HackManager::Update()
{
	for (int i = 0; i < updateHacksAmount; ++i)
	{
		updateHacks[i]->Update();
	}
}

void HackManager::List()
{
	for (int i = 0; i < updateHacksAmount; ++i)
	{
		updateHacks[i]->Info();
		std::cout << std::endl;
	}
	for (int i = 0; i < nonUpdateHacksAmount; ++i)
	{
		nonUpdateHacks[i]->Info();
		std::cout << std::endl;
	}
}

void HackManager::AddUpdateHack(Hack* hack)
{
	updateHacks[updateHacksAmount] = hack;
	++updateHacksAmount;
}

void HackManager::AddNonUpdateHack(Hack* hack)
{
	nonUpdateHacks[nonUpdateHacksAmount] = hack;
	++nonUpdateHacksAmount;
}

void HackManager::Info()
{
	for (int i = 0; i < updateHacksAmount; ++i)
	{
		updateHacks[i]->Info();
	}
}

Hack* HackManager::Get(std::string search)
{
	for (int i = 0; i < updateHacksAmount; ++i)
	{
		Hack* hack = updateHacks[i];
		for (std::string identifier : hack->identifiers)
		{
			if (identifier == search)
			{
				return hack;
			}
		}
	}
	for (int i = 0; i < nonUpdateHacksAmount; ++i)
	{
		Hack* hack = nonUpdateHacks[i];
		for (std::string identifier : hack->identifiers)
		{
			if (identifier == search)
			{
				return hack;
			}
		}
	}
	return nullptr;
}