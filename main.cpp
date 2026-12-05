#include <iostream>
#include <fstream>
#include <string>
#include <vector>

/**
 * Executes a symmetric, multi-character polyalphabetic bitwise XOR operation
 * across an unedited binary file stream.
 * 
 * @param inputFilePath  Path to the source file on disk.
 * @param outputFilePath Path where the resulting file will be written.
 * @param encryptionKey  The user-defined password string used to shift bits.
 * @return true if the process completes successfully; false otherwise.
 */
bool processFile(const std::string& inputFilePath, const std::string& outputFilePath, const std::string& encryptionKey) {
    // Prevent execution if the security key is completely blank
    if (encryptionKey.empty()) {
        std::cerr << "[CRITICAL ERROR]: Encryption/Decryption key cannot be empty.\n";
        return false;
    }

    // Open the input stream in strict binary mode to protect native byte integrity
    std::ifstream inputFile(inputFilePath, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "[FILE ERROR]: Failed to open input file: " << inputFilePath << "\n";
        std::cerr << "Verify that the path is correct and the file is not locked by another process.\n";
        return false;
    }

    // Open the output stream in strict binary mode
    std::ofstream outputFile(outputFilePath, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "[FILE ERROR]: Failed to generate or write to output file: " << outputFilePath << "\n";
        inputFile.close();
        return false;
    }

    size_t keyLength = encryptionKey.length();
    size_t byteCounter = 0;
    char currentByte;

    std::cout << "[STATUS]: Initializing stream processor pipeline...\n";

    // Read the file byte-by-byte until reaching the exact End-Of-File (EOF) marker
    while (inputFile.get(currentByte)) {
        // Calculate the rotating position within our key matrix using the modulo operator
        size_t activeKeyIndex = byteCounter % keyLength;
        char keyCharacter = encryptionKey[activeKeyIndex];

        // Perform the symmetrical Exclusive OR bitwise operation
        char scrambledByte = currentByte ^ keyCharacter;

        // Push the transformed byte straight to the output buffer
        outputFile.put(scrambledByte);

        // Advance file offset counter
        byteCounter++;
    }

    std::cout << "[SUCCESS]: Stream processing finalized.\n";
    std::cout << "[METRICS]: Safely processed " << byteCounter << " total bytes of data.\n";

    // Explicitly release file resources back to the operating system hosting layer
    inputFile.close();
    outputFile.close();

    return true;
}

int main() {
    std::cout << "========================================================\n";
    std::cout << "        SECURE BITWISE TEXT FILE ENCRYPTER/DECRYPTER   \n";
    std::cout << "========================================================\n";

    std::string inputPath, outputPath, passKey;
    int userChoice = 0;

    // Command interface main menu selection loop
    std::cout << "1. Encrypt a Plaintext File (.txt -> .enc)\n";
    std::cout << "2. Decrypt an Encrypted File (.enc -> .txt)\n";
    std::cout << "Please select an operational mode (1 or 2): ";
    if (!(std::cin >> userChoice)) {
        std::cerr << "[INPUT ERROR]: Invalid numeric menu selection.\n";
        return 1;
    }

    // Clean user choice inputs out of standard system processing buffer
    std::cin.ignore(256, '\n');

    if (userChoice != 1 && userChoice != 2) {
        std::cerr << "[INPUT ERROR]: Invalid selection option. Aborting execution.\n";
        return 1;
    }

    std::cout << "Enter the absolute or relative target file path: ";
    std::getline(std::cin, inputPath);

    std::cout << "Enter the secret password key: ";
    std::getline(std::cin, passKey);

    // Determine output file nomenclature based on selection choice
    if (userChoice == 1) {
        outputPath = inputPath + ".enc";
        std::cout << "[PROCESS]: Preparing encryption sequence...\n";
    } else {
        // Handle restoration naming cleanly
        if (inputPath.size() > 4 && inputPath.substr(inputPath.size() - 4) == ".enc") {
            outputPath = inputPath.substr(0, inputPath.size() - 4);
        } else {
            outputPath = "decrypted_" + inputPath;
        }
        std::cout << "[PROCESS]: Preparing decryption sequence...\n";
    }

    // Run the main cryptographic file manipulation method
    bool executionStatus = processFile(inputPath, outputPath, passKey);

    if (executionStatus) {
        std::cout << "\n[COMPLETED]: Process successfully executed.\n";
        std::cout << "Output File Asset Location: " << outputPath << "\n";
        std::cout << "========================================================\n";
    } else {
        std::cerr << "\n[TERMINATION]: Operation failed due to systemic anomalies.\n";
        std::cout << "========================================================\n";
        return 1;
    }
    std::cout << "\nPress Enter to exit the application...";
    std::cin.get(); // Forces the window to stay open until you press Enter
    return 0;
}

