#pragma once

#include <iostream>

class IAdapter
{
public:
	virtual void Attach() = 0;
	virtual void Detach() = 0;
	virtual std::string GetGameName() = 0;
};