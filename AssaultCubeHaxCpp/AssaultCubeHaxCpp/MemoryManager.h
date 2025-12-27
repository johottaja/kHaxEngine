#include "stdafx.h"

#pragma once

class MemoryManager
{
public:
	MemoryManager(HANDLE* handle, DWORD processID);
	~MemoryManager();

	void Read(LPVOID address, LPVOID value, size_t size);
	void Write(LPVOID address, LPVOID value, size_t size);
	void Patch(uint64_t address, std::vector<uint64_t> bytes);

	uint64_t ReadAddress32(uint64_t baseAddress, std::vector<uint64_t> offsets);

	void InitializeModules();
	uint64_t GetModule(std::string identifier);

private:
	HANDLE* processHandle;
	DWORD processID;
	std::vector<std::pair<std::string, uint64_t>> modules;
};
