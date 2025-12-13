/*
 * QR Code Generator - Command Line Tool
 * 
 * Usage: qrgen [options] <text>
 * Options:
 *   -l, --low        Low error correction (default)
 *   -m, --medium     Medium error correction
 *   -q, --quartile   Quartile error correction
 *   -h, --high       High error correction
 *   -p, --png        Output as PNG image (default: ASCII art)
 *   -o, --output     Output filename for PNG (default: qrcode.png)
 *   --help           Show this help message
 * 
 * Generates a QR code from the given text and displays it as ASCII art or PNG image.
 */

#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include "../QR-Code-generator/cpp/qrcodegen.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

using qrcodegen::QrCode;

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [options] <text>\n\n";
    std::cout << "Options:\n";
    std::cout << "  -l, --low        Low error correction (default)\n";
    std::cout << "  -m, --medium     Medium error correction\n";
    std::cout << "  -q, --quartile   Quartile error correction\n";
    std::cout << "  -h, --high       High error correction\n";
    std::cout << "  -p, --png        Output as PNG image (default: ASCII art)\n";
    std::cout << "  -o, --output     Output filename for PNG (default: qrcode.png)\n";
    std::cout << "  --char <c>       Character to use for black modules (default: [])\n";
    std::cout << "                   Example: --char \"@\" or --char \"#\"\n";
    std::cout << "  --help           Show this help message\n\n";
    std::cout << "Example:\n";
    std::cout << "  " << programName << " \"Hello, World!\"\n";
    std::cout << "  " << programName << " -h \"https://example.com\"\n";
    std::cout << "  " << programName << " --char \"@\" \"Test\"\n";
    std::cout << "  " << programName << " -p \"Test\" (saves to qrcode.png)\n";
    std::cout << "  " << programName << " -p -o myqr.png \"Test\"\n";
}

void printQr(const QrCode &qr, const std::string& blackChar = "[]") {
    int border = 2;
    std::string whiteModule = "  ";
    
    // Ensure black module has same width as white (2 chars)
    std::string blackModule = blackChar;
    if (blackModule.length() == 1) {
        blackModule = blackModule + blackModule;
    }
    
    for (int y = -border; y < qr.getSize() + border; y++) {
        for (int x = -border; x < qr.getSize() + border; x++) {
            std::cout << (qr.getModule(x, y) ? blackModule : whiteModule);
        }
        std::cout << std::endl;
    }
}

bool savePng(const QrCode &qr, const std::string& filename) {
    int border = 4;  // Border in modules
    int scale = 10;  // Each module is 10x10 pixels
    int size = qr.getSize();
    int imgSize = (size + border * 2) * scale;
    
    // Create image buffer (RGB, 3 channels)
    std::vector<unsigned char> image(imgSize * imgSize * 3);
    
    // Fill with white background
    for (size_t i = 0; i < image.size(); i++) {
        image[i] = 255;
    }
    
    // Draw QR code
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (qr.getModule(x, y)) {
                // Draw black module (scaled)
                int startX = (x + border) * scale;
                int startY = (y + border) * scale;
                
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        int px = startX + dx;
                        int py = startY + dy;
                        int idx = (py * imgSize + px) * 3;
                        image[idx] = 0;      // R
                        image[idx + 1] = 0;  // G
                        image[idx + 2] = 0;  // B
                    }
                }
            }
        }
    }
    
    // Write PNG file
    int result = stbi_write_png(filename.c_str(), imgSize, imgSize, 3, image.data(), imgSize * 3);
    return result != 0;
}

int main(int argc, char* argv[]) {
    // Default error correction level
    QrCode::Ecc errCorLvl = QrCode::Ecc::LOW;
    std::string text;
    std::string blackChar = "[]";
    bool outputPng = false;
    std::string outputFilename = "qrcode.png";
    
    // Parse command line arguments
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-l" || arg == "--low") {
            errCorLvl = QrCode::Ecc::LOW;
        } else if (arg == "-m" || arg == "--medium") {
            errCorLvl = QrCode::Ecc::MEDIUM;
        } else if (arg == "-q" || arg == "--quartile") {
            errCorLvl = QrCode::Ecc::QUARTILE;
        } else if (arg == "-h" || arg == "--high") {
            errCorLvl = QrCode::Ecc::HIGH;
        } else if (arg == "-p" || arg == "--png") {
            outputPng = true;
        } else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                outputFilename = argv[++i];
            } else {
                std::cerr << "Error: --output requires an argument\n";
                return 1;
            }
        } else if (arg == "--char") {
            if (i + 1 < argc) {
                blackChar = argv[++i];
            } else {
                std::cerr << "Error: --char requires an argument\n";
                return 1;
            }
        } else if (arg[0] == '-') {
            std::cerr << "Unknown option: " << arg << std::endl;
            printUsage(argv[0]);
            return 1;
        } else {
            // This is the text to encode
            if (!text.empty()) {
                text += " ";
            }
            text += arg;
        }
    }
    
    if (text.empty()) {
        std::cerr << "Error: No text provided to encode\n\n";
        printUsage(argv[0]);
        return 1;
    }
    
    try {
        // Generate QR Code
        const QrCode qr = QrCode::encodeText(text.c_str(), errCorLvl);
        
        if (outputPng) {
            // Save as PNG
            if (savePng(qr, outputFilename)) {
                std::cout << "QR code saved to: " << outputFilename << std::endl;
                std::cout << "Text: " << text << std::endl;
                std::cout << "QR Code version: " << qr.getVersion() << std::endl;
                std::cout << "Error correction level: ";
                switch (errCorLvl) {
                    case QrCode::Ecc::LOW:      std::cout << "Low"; break;
                    case QrCode::Ecc::MEDIUM:   std::cout << "Medium"; break;
                    case QrCode::Ecc::QUARTILE: std::cout << "Quartile"; break;
                    case QrCode::Ecc::HIGH:     std::cout << "High"; break;
                }
                std::cout << std::endl;
                return 0;
            } else {
                std::cerr << "Error: Failed to save PNG file" << std::endl;
                return 1;
            }
        } else {
            // Print information
            std::cout << "Text: " << text << std::endl;
            std::cout << "QR Code version: " << qr.getVersion() << std::endl;
            std::cout << "Error correction level: ";
            switch (errCorLvl) {
                case QrCode::Ecc::LOW:      std::cout << "Low"; break;
                case QrCode::Ecc::MEDIUM:   std::cout << "Medium"; break;
                case QrCode::Ecc::QUARTILE: std::cout << "Quartile"; break;
                case QrCode::Ecc::HIGH:     std::cout << "High"; break;
            }
            std::cout << "\n\n";
            
            // Print QR Code
            printQr(qr, blackChar);
        }
        
        return 0;
    } catch (const qrcodegen::data_too_long& e) {
        std::cerr << "Error: Data too long - " << e.what() << std::endl;
        std::cerr << "Try using a shorter text or lower error correction level." << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
