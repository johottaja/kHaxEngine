#include "FreezeHack.h"


FreezeHack::FreezeHack(MemoryManager* memoryManager, std::vector<std::string> identifiers, TYPES type, uint64_t baseAddress, std::vector<uint64_t> offsets, std::string targetValue)
{
	this->memoryManager = memoryManager;
	this->baseAddress = baseAddress;
	this->offsets = offsets;
	CalculateAddress();

	this->identifiers = identifiers;
	this->type = type;
	this->targetValue = targetValue;

	this->tag = "freeze_hack";

	switch (type)
	{
		case INT8:
			this->updateFunction = &FreezeHack::UpdateInt8;
			break;
		case INT16:
			this->updateFunction = &FreezeHack::UpdateInt16;
			break;
		case INT32:
			this->updateFunction = &FreezeHack::UpdateInt32;
			break;
		case INT64:
			this->updateFunction = &FreezeHack::UpdateInt64;
			break;
		case FLOAT:
			this->updateFunction = &FreezeHack::UpdateFloat32;
			break;
		case DOUBLE:
			this->updateFunction = &FreezeHack::UpdateFloat64;
			break;
	}
}

FreezeHack::~FreezeHack()
{
}

void FreezeHack::Update()
{
	if (enabled)
	{
		(this->*updateFunction)();
	}
}

void FreezeHack::CalculateAddress()
{
	address = memoryManager->ReadAddress32(baseAddress, offsets);
}

LPVOID FreezeHack::GetTargetValueLP(std::string str)
{
	switch (type)
	{
		case INT8:
			static int8_t integer8 = (int8_t)std::stoi(str);
			return (LPVOID)&integer8;
		case INT16:
			static int16_t integer16 = (int16_t)std::stoi(str);
			return (LPVOID)&integer16;
		case INT32:
			static int integer32 = std::stoi(str);
			return (LPVOID)&integer32;
		case INT64:
			static long long integer64 = std::stoll(str);
			return (LPVOID)&integer64;
		case FLOAT:
			static float float32 = (int)std::stof(str);
			return (LPVOID)&float32;
		case DOUBLE:
			static double float64 = (int)std::stod(str);
			return (LPVOID)&float64;
	}
}

void FreezeHack::Info()
{
	std::cout << identifiers[0] << std::endl;
	std::cout << "  Tag: " << tag << std::endl;
	std::cout << "  Identifiers: ";
	
	for (std::string identifier : identifiers)
	{
		std::cout << identifier << " ";
	}
	std::cout << std::endl << "  Address: 0x" << std::uppercase << std::hex << address << std::endl;
	std::cout << "  Target value: " << targetValue << std::endl;
}

void FreezeHack::Enable()
{
	enabled = true;
}

void FreezeHack::Disable()
{
	enabled = false;
}

void FreezeHack::CustomCommand(std::vector<std::string> args)
{
	std::cout << "unrecognized command" << std::endl;
}

void FreezeHack::UpdateInt8()
{

	int8_t value = (int8_t)(std::stoi(targetValue));
	memoryManager->Write((LPVOID)address, (LPVOID)&value, sizeof(int8_t));
}

void FreezeHack::UpdateInt16()
{

	int16_t value = (int16_t)(std::stoi(targetValue));
	memoryManager->Write((LPVOID)address, (LPVOID)&value, sizeof(int16_t));
}

void FreezeHack::UpdateInt32()
{

	int value = std::stoi(targetValue);
	memoryManager->Write((LPVOID)address, (LPVOID)&value, sizeof(int));
}

void FreezeHack::UpdateInt64()
{

	int64_t value = std::stoll(targetValue);
	memoryManager->Write((LPVOID)address, (LPVOID)&value, sizeof(int64_t));
}

void FreezeHack::UpdateFloat32()
{

	float value = std::stof(targetValue);
	memoryManager->Write((LPVOID)address, (LPVOID)&value, sizeof(float));
}

void FreezeHack::UpdateFloat64()
{

	double value = std::stod(targetValue);
	memoryManager->Write((LPVOID)address, (LPVOID)&value, sizeof(double));
}