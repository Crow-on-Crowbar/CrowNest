#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include "ManifestLoader.h"

AdapterManifest ManifestLoader::LoadManifest(std::string path)
{
	AdapterManifest manifest;

	std::cout << "Loading: " << path << std::endl;
    std::ifstream file(path);
    nlohmann::json j = nlohmann::json::parse(file);
    std::string gameName = j["gameName"];
	std::string gameExe = j["gameExe"];
	std::string dllName = j["dllName"];
	std::string version = j["version"];

	manifest.gameName = gameName;
	manifest.gameExe = gameExe;
	manifest.dllName = dllName;
	manifest.version = version;
	std::cout << "Parsed: " << manifest.gameExe << std::endl;
	return manifest;

}
