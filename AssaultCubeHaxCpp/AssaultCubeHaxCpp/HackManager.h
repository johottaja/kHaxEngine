#include "stdafx.h"
#include "MemoryManager.h"
#include "Hack.h"
#include "FreezeHack.h"
#include "PatchHack.h"
#include "Aimbot.h"

#pragma once

class HackManager
{
public:
	HackManager(MemoryManager* memoryManager);
	~HackManager();

	void Update();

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