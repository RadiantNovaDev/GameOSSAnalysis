#include "Base64.h"
#include <iostream>
#include <string>
#include <cstring>

void printUsage(const char* programName) {
    std::cout << "Usage:\n";
    std::cout << "  " << programName << " encode <text>  - Encode text to Base64\n";
    std::cout << "  " << programName << " decode <base64> - Decode Base64 to text\n";
    std::cout << "\nExamples:\n";
    std::cout << "  " << programName << " encode \"Hello World\"\n";
    std::cout << "  " << programName << " decode \"SGVsbG8gV29ybGQ=\"\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printUsage(argv[0]);
        return 1;
    }

    std::string command = argv[1];
    std::string input = argv[2];

    if (command == "encode") {
        std::string encoded = macaron::Base64::Encode(input);
        std::cout << "Encoded: " << encoded << std::endl;
    } 
    else if (command == "decode") {
        std::string decoded;
        std::string error = macaron::Base64::Decode(input, decoded);
        
        if (!error.empty()) {
            std::cerr << "Error: " << error << std::endl;
            return 1;
        }
        
        std::cout << "Decoded: " << decoded << std::endl;
    } 
    else {
        std::cerr << "Unknown command: " << command << std::endl;
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
