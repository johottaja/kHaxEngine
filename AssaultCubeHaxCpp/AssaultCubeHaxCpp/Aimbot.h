#define _USE_MATH_DEFINES

#include "Hack.h"
#include "stdafx.h"
#include <cmath>
#include <math.h>

#pragma once

using json = nlohmann::json;

class Aimbot : public Hack
{
public:
	Aimbot(MemoryManager* memoryManager, json config);
	~Aimbot();

	uint64_t entityListAddress;
	uint64_t localPlayerAddress;

	uint64_t nameOffset;
	uint64_t healthOffset;
	uint64_t headXOffset;
	uint64_t headYOffset;
	uint64_t headZOffset;
	uint64_t playerYawOffset;
	uint64_t playerPitchOffset;

	void Update();
	void Info();
	void AimAt(uint32_t enemy);
	float DistanceFromPlayer(uint32_t enemy);
	void Parse();

private:
	json config;
};

