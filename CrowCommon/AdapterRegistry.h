#pragma once
#include <string>
#include <vector>
#include "AdapterManifest.h"

class AdapterRegistry
{
public:
	void LoadAll();
	std::string FindAdapter(std::string exeName);
	AdapterManifest FindManifest(std::string exeName);

private:
	std::vector<AdapterManifest> _manifests;
};