#include <iostream>
#include <filesystem>
#include "AdapterRegistry.h"
#include "ManifestLoader.h"

void AdapterRegistry::LoadAll()
{
    std::cout << "Current path: " << std::filesystem::current_path() << std::endl;
    try
    {
        for (auto& file : std::filesystem::directory_iterator("Adapters/"))
        {
            if (file.path().extension() != ".manifest") continue;
            ManifestLoader loader;
            AdapterManifest manifest = loader.LoadManifest(file.path().string());
            _manifests.push_back(manifest);

        }
    }
    catch (std::exception& e)
    {
        std::cout << "LoadAll error: " << e.what() << std::endl;
    }
}

std::string AdapterRegistry::FindAdapter(std::string exeName)
{
	for (auto& manifest : _manifests)
	{
		if (manifest.gameExe == exeName)
		{
			return manifest.dllName;
		}
	}
	throw std::runtime_error("Adapter not found for " + exeName);
}

AdapterManifest AdapterRegistry::FindManifest(std::string exeName)
{
    for (auto& manifest : _manifests)
    {
        if (manifest.gameExe == exeName)
        {
            return manifest;
        }
	}
	throw std::runtime_error("Manifest not found for " + exeName);
}
