# text-file-encrypter

A lightweight command-line utility built in C++ to encrypt and decrypt text files using symmetric XOR bitwise operations and a user-defined key.

## Features
- **Symmetric Encryption & Decryption:** Uses bitwise XOR (`^`) logic so the same key can both encrypt and restore the original file.
- **File I/O Handling:** Reads and writes `.txt` files directly via C++ `<fstream>`.
- **Fast Execution:** Minimal memory overhead using standard C++ libraries with zero external dependencies.

## How It Works
Each character in the input file is combined with a user-provided key using the bitwise XOR operator:
```text
Encrypted Char = Original Char ^ Key
Original Char  = Encrypted Char ^ Key
```

## How to Compile and Run
1. Clone the repository:
   ```bash
   git clone https://github.com
   cd text-file-encrypter
   ```
2. Compile using `g++`:
   ```bash
   g++ main.cpp -o encrypter
   ```
3. Run the executable:
   ```bash
   ./encrypter
   ```
