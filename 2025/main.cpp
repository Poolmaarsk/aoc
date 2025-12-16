#include "src/common/Logger.hpp"
#include <iostream>

int main(int argc, char const *argv[])
{
	init_logging();
    LOG_INFO("Hello, Advent of Code 2025!");
	return 0;
}
