#pragma once

#include "stdafx.h"
#include "MemoryManager.h"
#include "Hack.h"

class HackManager
{
public:
	HackManager(MemoryManager* memoryManager);
	~HackManager();

	void Update();

	void List();

	void AddUpdateHack(Hack* hack);
	void AddNonUpdateHack(Hack* hack);
	void Info();

	Hack* Get(std::string search);
private:
	MemoryManager* memoryManager;
	
	Hack* updateHacks [8];
	Hack* nonUpdateHacks [8];

	int updateHacksAmount = 0;
	int nonUpdateHacksAmount = 0;
};