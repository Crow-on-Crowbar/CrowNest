#include "SafeMode.h"

SafeMode::SafeMode(int maxFailures)
{
    this->maxFailures = maxFailures;
    failureCount = 0;
}

void SafeMode::RecordFailure()
{
	failureCount++;
}

bool SafeMode::IsSafe()
{
	if (failureCount < maxFailures)
	{
		return true;
	}

	return false;
}

void SafeMode::Reset()
{
	failureCount = 0;
}

