#include "Timer.h"

Timer::Timer() {
	lastFrame = steady_clock::now();
}

float Timer::GetDeltaTime() {
	float deltaTime = duration<float>(steady_clock::now() - lastFrame).count();
	return deltaTime;
}

void Timer::Tick() {
	lastFrame = steady_clock::now();
}
