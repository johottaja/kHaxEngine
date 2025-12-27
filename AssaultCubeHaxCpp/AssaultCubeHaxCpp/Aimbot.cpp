#include "Aimbot.h"

Aimbot::Aimbot(MemoryManager* memoryManager, json config)
{
	this->memoryManager = memoryManager;
	this->config = config;
	
}


Aimbot::~Aimbot()
{
}

void Aimbot::Parse()
{
	std::string elModuleName = config["entity-list-module"].get<std::string>();
	uint64_t elBaseOffset = std::stoull(config["entity-list-base-offset"].get<std::string>(), 0, 16);
	uint64_t elBaseAddress = memoryManager->GetModule(elModuleName) + elBaseOffset;

	std::string lpModuleName = config["local-player-module"].get<std::string>();
	uint64_t lpBaseOffset = std::stoll(config["local-player-base-offset"].get<std::string>(), 0, 16);
	uint64_t lpBaseAddress = memoryManager->GetModule(lpModuleName) + lpBaseOffset;

	std::vector<uint64_t> pointerPath = { std::stoull(config["entity-list-pointer-path"].get<std::string>(), 0, 16) };
	this->entityListAddress = memoryManager->ReadAddress32(elBaseAddress, pointerPath);

	pointerPath = { 0x00 };
	this->localPlayerAddress = memoryManager->ReadAddress32(lpBaseAddress, pointerPath);

	uint32_t test;
	memoryManager->Read((LPVOID)lpBaseAddress, &test, sizeof(uint32_t));

	this->nameOffset = std::stoull(config["name-offset"].get<std::string>(), 0, 16);
	this->healthOffset = std::stoull(config["health-offset"].get<std::string>(), 0, 16);
	this->headXOffset = std::stoull(config["head-x-offset"].get<std::string>(), 0, 16);
	this->headYOffset = std::stoull(config["head-y-offset"].get<std::string>(), 0, 16);
	this->headZOffset = std::stoull(config["head-z-offset"].get<std::string>(), 0, 16);
	this->playerYawOffset = std::stoull(config["yaw-offset"].get<std::string>(), 0, 16);
	this->playerPitchOffset = std::stoull(config["pitch-offset"].get<std::string>(), 0, 16);

	this->identifiers = { "aimbot" };
}

void Aimbot::Update()
{
	uint32_t address;

	uint32_t lastEntity = 0;

	uint32_t nearestEntityAddress = 0;

	float smallestLength = 9999;

	for (int i = 0; i < 32; i++)
	{
		uint32_t testEntity;
		address = entityListAddress + i * 0x04;
		memoryManager->Read((LPVOID)address, &testEntity, sizeof(uint32_t));

		if (lastEntity == testEntity || i == 32) break;

		int health;
		address = testEntity + healthOffset;
		memoryManager->Read((LPVOID)address, &health, sizeof(int));

		if (health <= 0)
		{
			continue;
		}

		float length = DistanceFromPlayer(testEntity);
		if (length < smallestLength)
		{
			smallestLength = length;
			nearestEntityAddress = testEntity;
		}

		lastEntity = testEntity;
		//std::cout << std::hex << entityListAddress + i * 0x04 << std::endl;

	}

	AimAt(nearestEntityAddress);
}

void Aimbot::AimAt(uint32_t enemy)
{
	uint64_t address;

	float enemyX;
	address = enemy + headXOffset;
	memoryManager->Read((LPVOID)address, &enemyX, sizeof(float));
	float enemyY;
	address = enemy + headYOffset;
	memoryManager->Read((LPVOID)address, &enemyY, sizeof(float));
	float enemyZ;
	address = enemy + headZOffset;
	memoryManager->Read((LPVOID)address, &enemyZ, sizeof(float));

	float playerX;
	address = localPlayerAddress + headXOffset;
	memoryManager->Read((LPVOID)address, &playerX, sizeof(float));
	float playerY;
	address = localPlayerAddress + headYOffset;
	memoryManager->Read((LPVOID)address, &playerY, sizeof(float));
	float playerZ;
	address = localPlayerAddress + headZOffset;
	memoryManager->Read((LPVOID)address, &playerZ, sizeof(float));

	float xDiff = enemyX - playerX;
	float yDiff = enemyY - playerY;
	float zDiff = enemyZ - playerZ;

	float xangle = std::atan2(yDiff, xDiff);
	float xangleD = xangle * (180 / M_PI) + 90;

	float length = (float)std::sqrt(xDiff * xDiff + yDiff * yDiff + zDiff * zDiff);
	float yangle = (float)std::asin(zDiff / length);
	float yangleD = yangle * (180 / M_PI);

	address = localPlayerAddress + playerYawOffset;
	memoryManager->Write((LPVOID)address, &xangleD, sizeof(float));
	address = localPlayerAddress + playerPitchOffset;
	memoryManager->Write((LPVOID)address, &yangleD, sizeof(float));
}

float Aimbot::DistanceFromPlayer(uint32_t enemy)
{
	uint64_t address;

	float enemyX;
	address = enemy + headXOffset;
	memoryManager->Read((LPVOID)address, &enemyX, sizeof(float));
	float enemyY;
	address = enemy + headYOffset;
	memoryManager->Read((LPVOID)address, &enemyY, sizeof(float));
	float enemyZ;
	address = enemy + headZOffset;
	memoryManager->Read((LPVOID)address, &enemyZ, sizeof(float));

	float playerX;
	address = localPlayerAddress + headXOffset;
	memoryManager->Read((LPVOID)address, &playerX, sizeof(float));
	float playerY;
	address = localPlayerAddress + headYOffset;
	memoryManager->Read((LPVOID)address, &playerY, sizeof(float));
	float playerZ;
	address = localPlayerAddress + headZOffset;
	memoryManager->Read((LPVOID)address, &playerZ, sizeof(float));

	float xDiff = enemyX - playerX;
	float yDiff = enemyY - playerY;
	float zDiff = enemyZ - playerZ;

	float length = std::sqrt(xDiff * xDiff + yDiff * yDiff + zDiff * zDiff);

	return length;
}

void Aimbot::Info()
{
	uint32_t address;

	uint32_t lastEntity = 0;

	uint32_t nearestEntityAddress = 0;

	float smallestLength = 9999;

	for (int i = 0; i < 32; i++)
	{
		uint32_t testEntity;
		address = entityListAddress + i * 0x04;
		memoryManager->Read((LPVOID)address, &testEntity, sizeof(uint32_t));

		std::cout << std::hex << i << std::endl;

		if (lastEntity == testEntity || i == 32) break;

		int health;
		address = testEntity + healthOffset;
		memoryManager->Read((LPVOID)address, &health, sizeof(int));

		if (health <= 0)
		{
			continue;
		}

		float length = DistanceFromPlayer(testEntity);
		if (length < smallestLength)
		{
			smallestLength = length;
			nearestEntityAddress = testEntity;
		}

		lastEntity = testEntity;
		//std::cout << std::hex << entityListAddress + i * 0x04 << std::endl;

	}

	AimAt(nearestEntityAddress);
}