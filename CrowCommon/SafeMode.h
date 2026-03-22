#pragma once
class SafeMode
{
public:
	SafeMode(int maxFailures = 3);
	void RecordFailure();
	bool IsSafe();
	void Reset();

private:
	int maxFailures = 3;
	int failureCount = 0;
};

