#pragma once

#include <string>
#include "AdapterManifest.h"

class ManifestLoader
{
public:
	AdapterManifest LoadManifest(std::string path);
};