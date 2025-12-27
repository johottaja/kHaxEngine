#include "HackThread.h"

HackThread::HackThread(HackManager* hackManager)
{
	this->hackManager = hackManager;
	this->running = true;
}

HackThread::HackThread()
{

}


HackThread::~HackThread()
{
}

void HackThread::Run()
{
	//std::cout << "HackThread started!" << std::endl;
	auto startTimeHackLoop = std::chrono::high_resolution_clock::now();
	auto startTimeFrameLoop = std::chrono::high_resolution_clock::now();

	long long SECOND = 1000000;
	long long frameTime = 1000;

	int frameCounter = 0;

	while (running)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
		auto elapsedTimeHackLoop = std::chrono::high_resolution_clock::now() - startTimeHackLoop;
		long long passedTimeHackLoop = std::chrono::duration_cast<std::chrono::microseconds>(elapsedTimeHackLoop).count();

		auto elapsedTimeFrameLoop = std::chrono::high_resolution_clock::now() - startTimeFrameLoop;
		long long passedTimeFrameLoop = std::chrono::duration_cast<std::chrono::microseconds>(elapsedTimeFrameLoop).count();

		if (passedTimeHackLoop >= frameTime)
		{
			++frameCounter;
			hackManager->Update();
			startTimeHackLoop = std::chrono::high_resolution_clock::now();
		}

		if (passedTimeFrameLoop >= SECOND)
		{
			startTimeFrameLoop = std::chrono::high_resolution_clock::now();
			SetConsoleTitleA(("FPS: " + std::to_string(frameCounter)).c_str());
			frameCounter = 0;
		}
	}
	//std::cout << "HackThread stopped!" << std::endl;
}

void HackThread::Quit()
{
	running = false;
}