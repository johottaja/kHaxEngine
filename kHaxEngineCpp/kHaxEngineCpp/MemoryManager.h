#pragma once

#include "stdafx.h"

class MemoryManager
{
public:
	MemoryManager(HANDLE* handle, DWORD processID);
	~MemoryManager();

	void Read(LPVOID address, LPVOID value, size_t size);
	void Write(LPVOID address, LPVOID value, size_t size);
	void Patch(uint64_t address, std::vector<uint16_t> bytes);

	DWORD GetProcessID();

	uint64_t ReadAddress32(uint64_t baseAddress, std::vector<uint64_t> offsets);
private:
	HANDLE* processHandle;
	DWORD processID;
};
