#pragma once

#include "stdafx.h"
#include "MemoryManager.h"

class Hack
{
public:
	Hack();
	~Hack();

	virtual void Update();
	virtual void Info();
	virtual void Enable();
	virtual void Disable();
	virtual void CustomCommand(std::vector<std::string>);

	std::vector<std::string> identifiers;
	std::string tag = "undefiened";
	
protected:
	MemoryManager* memoryManager;
};