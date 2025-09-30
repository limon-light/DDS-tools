#include <iostream>
#include <fstream>
#include <cstdint>
#include <string>
#include <thread>
#include <chrono>

std::string fourcc_to_string(uint32_t fourcc) {
    char chars[5] = { 0 };
    chars[0] = (fourcc & 0xFF);
    chars[1] = (fourcc >> 8) & 0xFF;
    chars[2] = (fourcc >> 16) & 0xFF;
    chars[3] = (fourcc >> 24) & 0xFF;
    return std::string(chars);
}

void print_dds_info(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: failed to open file " << filename << "\n";
        return;
    }

    uint32_t magic = 0;
    file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    if (magic != 0x20534444) {
        std::cerr << "This is not a valid DDS file.\n";
        return;
    }

    uint8_t header[124];
    file.read(reinterpret_cast<char*>(header), sizeof(header));
    if (!file) {
        std::cerr << "Error reading DDS header.\n";
        return;
    }

    uint32_t height = *reinterpret_cast<uint32_t*>(header + 8);
    uint32_t width = *reinterpret_cast<uint32_t*>(header + 12);
    uint32_t mipMapCount = *reinterpret_cast<uint32_t*>(header + 28);
    uint32_t fourcc = *reinterpret_cast<uint32_t*>(header + 80);

    std::cout << "DDS file: " << filename << "\n";
    std::cout << "Width: " << width << "\n";
    std::cout << "Height: " << height << "\n";
    std::cout << "MipMap count: " << mipMapCount << "\n";

    if (fourcc != 0) {
        std::cout << "Format: " << fourcc_to_string(fourcc) << "\n";
    }
    else {
        std::cout << "Format not compressed, probably RGBA\n";
    }
}

int main() {
    std::string filename;
    std::cout << "Enter DDS file path: ";
    std::getline(std::cin, filename);

    while (true) {
        std::cout << "\nDDS tools available:\n";
        std::cout << "1. Show DDS info\n";
        std::cout << "2. Show raw file size (bytes)\n";
        std::cout << "3. Exit\n";
        std::cout << "Choose an option (1, 2 or 3): ";
        int choice = 0;
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            print_dds_info(filename);
        }
        else if (choice == 2) {
            std::ifstream file(filename, std::ios::binary | std::ios::ate);
            if (!file) {
                std::cerr << "Error: failed to open file " << filename << "\n";
            }
            else {
                std::streamsize size = file.tellg();
                std::cout << "Raw DDS file size: " << size << " bytes\n";
            }
        }
        else if (choice == 3) {
            break;
        }
        else {
            std::cout << "Invalid option.\n";
        }

        std::cout << "Returning to menu in 2 seconds...\n";
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    return 0;
}