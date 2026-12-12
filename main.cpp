#include <iostream>
#include <algorithm>
#include <cctype>
#include "processing/saveManager.h"
#include "game.h"

int main() {
    std::string newWorldPrompt;
    std::string filename;
    BlockWorld worldBlocks;

    std::cout << "New world y/n: ";
    std::cin >> newWorldPrompt;
    std::transform(newWorldPrompt.begin(), newWorldPrompt.end(), newWorldPrompt.begin(), [](unsigned char c){ return std::tolower(c); });

    if (newWorldPrompt == "y") {
        int seed;
        std::cout << "New world seed: ";
        std::cin >> seed;
        worldBlocks = generateWorld(seed);
        std::cout << "Enter File Name: ";
        std::cin >> filename;
        saveWorld(worldBlocks, filename);
    } else {
        std::cout << "Enter File Name: ";
        std::cin >> filename;
        worldBlocks = loadWorld(filename);
    }
}