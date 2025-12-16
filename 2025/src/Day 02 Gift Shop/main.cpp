#include "common/Logger.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <stdexcept>

std::vector<std::string> split(const std::string& s, const std::string& delimiter)
{
    size_t pos_start = 0,
		pos_end,
		delim_len = delimiter.length();
    std::string token;
    std::vector<std::string> res;

    while ((pos_end = s.find(delimiter, pos_start)) != std::string::npos) {
        token = s.substr (pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back (token);
    }

    res.push_back (s.substr (pos_start));
    return res;
}

int main(int argc, char const *argv[])
{
	init_logging();
	LOG_INFO("Day 02 Gift Shop");

	namespace fs = std::filesystem;
    // Build path to file inside "resources"
    fs::path resourceDir = "resources";
	fs::path filePath;

	if (argc > 2)
	{
		filePath = fs::path(argv[1]);
	}
	else
	{
		filePath = resourceDir / "input.txt";
	}

	std::ifstream file(filePath);

	if (!file.is_open())
	{
		LOG_ERROR("Failed to open: {}", filePath.string());
		return 1;
	}

	std::string line;
	std::getline(file, line);
    auto tokens = split(line, ",");

	try
	{
		for (const auto& token : tokens)
		{
			std::size_t pos = token.find('-');
			if (pos == std::string::npos)
			{
				continue;
			}
			
			std::string firstPart = token.substr(0, pos);
			std::string secondPart = token.substr(pos + 1);

			if (firstPart.size() % 2 != 0 && secondPart.size() % 2 != 0)
			{
				continue;
			}
			unsigned long long firstValue = std::stoull(firstPart);
			unsigned long long secondValue = std::stoull(secondPart);
			LOG_INFO("First: {}, Second: {}", firstValue, secondValue);
		}
	}
	catch(const std::exception& e)
	{
		handle_exception(e);
        return 1;
	}

	return 0;
}
