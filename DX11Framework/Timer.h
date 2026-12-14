#pragma once
#include <chrono>
using namespace std::chrono;

class Timer {
	steady_clock::time_point lastFrame;
public:
	Timer();
	float GetDeltaTime();
	void Tick();
};