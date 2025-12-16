#include "../common/Logger.hpp"
#include "MechanicalDecoySafe.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

/*
g++ -std=c++17 -O2 -Wall -Wextra -I./src -o build/SecretEntrance.exe src/*.cpp
*/

// North Pole base 
int main(int argc, char const *argv[])
{
	init_logging();
    LOG_INFO("Starting SecretEntrance");

	namespace fs = std::filesystem;
    // Build path to file inside "resources"
    fs::path resourceDir = "../resources";
	fs::path filePath;

	if (argc > 2)
	{
		filePath = fs::path(argv[1]);
		LOG_INFO("Using input file from command line: {}", filePath.string());
	}
	else
	{
		filePath = resourceDir / "input_ff.txt";
	}

    std::ifstream file(filePath);

    if (!file.is_open())
    {
        LOG_ERROR("Failed to open: {}", filePath.string());
        return 1;
    }

    RotationSequence rotationSequence;
    std::string line;
    while (std::getline(file, line))
    {
        // LOG_DEBUG("Read line: {}", line);
        if (line.length() <= 1)
        {
            continue;
        }

        Rotation direction = (line[0] == 'L') ? Rotation::LEFT : Rotation::RIGHT;
        int distance = std::stoi(line.substr(1));
        rotationSequence.push_back({ direction, distance });
    }

	const int dialSize = 100;
	const int initialDialPosition = 50;
	const int trackedPosition = 0;
	{
		MechanicalDecoySafe safe(dialSize, initialDialPosition, trackedPosition);
		safe.turn(rotationSequence);
		LOG_INFO("Landing count (turn): {}", safe.landingCount());
	}

	{
		MechanicalDecoySafe safe(dialSize, initialDialPosition, trackedPosition);
		safe.turn2(rotationSequence);
    	LOG_INFO("Landing count (turn2): is 6638 == {}", safe.landingCount());
	}

    LOG_INFO("Exiting");
    return 0;
}
