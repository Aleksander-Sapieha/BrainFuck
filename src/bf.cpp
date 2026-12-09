// Main entry point for the BrainFuck interpreter program

#include "bf.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

namespace bf {
    [[ noreturn ]] void Interpreter::run(const std::string& code) {
            std::vector<unsigned char> tape(30000, 0);
            size_t ptr = 0;
            for (size_t i = 0; i < code.size(); ++i) {
                switch (code[i]) {
                    case '>': ++ptr; break;
                    case '<': --ptr; break;
                    case '+': ++tape[ptr]; break;
                    case '-': --tape[ptr]; break;
                    case '.': std::cout << tape[ptr]; break;
                    case ',': std::cin >> tape[ptr]; break;
                    case '[':
                        if (tape[ptr] == 0) {
                            int loop = 1;
                            while (loop > 0) {
                                ++i;
                                if (code[i] == '[') ++loop;
                                if (code[i] == ']') --loop;
                            }
                        }
                        break;
                    case ']':
                        if (tape[ptr] != 0) {
                            int loop = 1;
                            while (loop > 0) {
                                --i;
                                if (code[i] == '[') --loop;
                                if (code[i] == ']') ++loop;
                            }
                        }
                        break;
                }
            }
        }
}

int main(int argc, char* argv[]) {
    // Check if a file was provided
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file.bf>" << std::endl;
        return 1;
    }

    // Open the BrainFuck file
    FILE* file = fopen(argv[1], "r");
    if (!file) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return EXIT_FAILURE;
    }

    // Read the file contents into a string
    std::string code;
    char c;
    while ((c = fgetc(file)) != EOF) {
        code += c;
    }
    fclose(file);

    bf::Interpreter interpreter;
    interpreter.run(code);

    return EXIT_SUCCESS;
}