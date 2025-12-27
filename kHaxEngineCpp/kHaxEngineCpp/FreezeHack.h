#pragma once

#include "stdafx.h"
#include "Hack.h"

class FreezeHack : public Hack
{
public:
	enum TYPES { INT8, INT16, INT32, INT64, FLOAT, DOUBLE };

	FreezeHack(MemoryManager* memoryManager, std::vector<std::string> identifiers, TYPES type, uint64_t baseAddress, std::vector<uint64_t> offsets, std::string targetValue);
	~FreezeHack();

	void Update();
	void CalculateAddress();

	LPVOID GetTargetValueLP(std::string);
	
	void Info();

	void Disable();
	void Enable();
	void CustomCommand(std::vector<std::string> args);

	void UpdateInt8();
	void UpdateInt16();
	void UpdateInt32();
	void UpdateInt64();
	void UpdateFloat32();
	void UpdateFloat64();

protected:
	uint64_t address;
	uint64_t baseAddress;
	std::vector<uint64_t> offsets;
	TYPES type;

	void(FreezeHack::*updateFunction)();
	std::string targetValue;

	bool enabled = true;
};

