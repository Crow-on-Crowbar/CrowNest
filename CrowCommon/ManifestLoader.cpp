#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include "ManifestLoader.h"

AdapterManifest ManifestLoader::LoadManifest(std::string path)
{
	AdapterManifest manifest;

	std::cout << "Loading: " << path << '\n';
    std::ifstream file(path);
    nlohmann::json j = nlohmann::json::parse(file);
    std::string gameName = j["gameName"];
	std::string gameExe = j["gameExe"];
	std::string dllName = j["dllName"];
	std::string version = j["version"];
	int injectDelayMs = j["inject_delay_ms"];

	manifest.gameName = gameName;
	manifest.gameExe = gameExe;
	manifest.dllName = dllName;
	manifest.version = version;
	manifest.injectDelayMs = j.value("inject_delay_ms", 0);

	std::cout << "Parsed: " << manifest.gameExe << '\n';
	return manifest;

}
