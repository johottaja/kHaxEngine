#include "stdafx.h"
#include "MemoryManager.h"

#pragma once

class Hack
{
public:
	Hack();
	~Hack();

	virtual void Update();
	virtual void Info();

	std::vector<std::string> identifiers;
	
protected:
	MemoryManager* memoryManager;
};