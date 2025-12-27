#include "MemoryManager.h"

MemoryManager::MemoryManager(HANDLE* handle, DWORD processID)
{
	this->processHandle = handle;
	this->processID = processID;
}

MemoryManager::~MemoryManager()
{
}

void MemoryManager::Read(LPVOID address, LPVOID value, size_t size)
{
	ReadProcessMemory(*processHandle, address, value, size, 0);
}

void MemoryManager::Write(LPVOID address, LPVOID value, size_t size)
{
	WriteProcessMemory(*processHandle, address, value, size, 0);
}

void MemoryManager::Patch(uint64_t address, std::vector<uint16_t> bytes)
{
	for (int i = 0; i < bytes.size(); ++i)
	{
		uint16_t byte = bytes[i];
		uint64_t addr = address + i;
		Write((LPVOID)addr, &byte, 1);
	}
}

DWORD MemoryManager::GetProcessID()
{
	return processID;
}

uint64_t MemoryManager::ReadAddress32(uint64_t baseAddress, std::vector<uint64_t> offsets)
{
	uint32_t address = baseAddress;
	for (uint64_t offset : offsets)
	{
		Read((LPVOID)address, &address, sizeof(address));
		address += offset;
	}
	return address;
}