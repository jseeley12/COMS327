#include <iostream>
#include <stdio.h>
#include <fstream>
#include <cstring>
#include <sstream>
#include <string>
#include <iomanip>
#include <vector>
#include <limits>
#include <cstdlib>
#include <filesystem>

#include "data.h"

void parseCSVLineAndPrint(const std::string& line) {
    std::stringstream ss(line);
    std::string token;

    bool firstToken = true;

    while (std::getline(ss, token, ',')) {
        if (!token.empty()) {
            if (!firstToken) {
                std::cout << ",";
            }
            std::cout << token;
            firstToken = false;
        }
    }
    std::cout << std::endl; 
}


void parseCSVFileAndPrint(const std::string& filename) {
    std::ifstream file;

    // Opening File
    file.open("/share/cs327/pokedex/pokedex/data/csv/" + filename + ".csv");
    if (!file.is_open()) {
        file.open(std::string(std::getenv("HOME")) + "/.poke327/pokedex/pokedes/data/csv/" + filename + ".csv");
        if (!file.is_open()) {
            file.open("C:/Users/j/OneDrive/Documents/COMS327-SPRING/pokedex/pokedex/data/csv/" + filename + ".csv");
            if (!file.is_open()) {
                std::cerr << "The file you entered: '" << filename << ".csv' was not found." << std::endl;
                return;
            }
        }
    }

    // Parse and print
    std::string line;
    while (std::getline(file, line)) {
        parseCSVLineAndPrint(line);
    }

    file.close();
}