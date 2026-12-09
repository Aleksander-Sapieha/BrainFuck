// Main entry point for the BrainFuck interpreter program

#include "bf.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

namespace bf {
    void Interpreter::run(const std::string& code) {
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
                    case '@': std::exit(EXIT_SUCCESS); break;
                    case '#': std::cout << static_cast<int>(tape[ptr]); break;
                    case '?': tape[ptr] = 0; break;
                    case '!': std::exit(EXIT_FAILURE); break;
                    case 'j': {
                        if (i + 1 >= code.size() || code[i + 1] < '0' || code[i + 1] > '9') {
                            std::cerr << "Error: j requires a nonnegative decimal argument" << std::endl;
                            std::exit(EXIT_FAILURE);
                        }
                        if (ptr >= tape.size()) {
                            std::cerr << "Error: j would move the pointer outside the tape" << std::endl;
                            std::exit(EXIT_FAILURE);
                        }
                        const size_t limit = tape.size() - 1 - ptr;
                        size_t steps = 0;
                        while (i + 1 < code.size() && code[i + 1] >= '0' && code[i + 1] <= '9') {
                            const size_t digit = code[++i] - '0';
                            if (steps > limit / 10 || (steps == limit / 10 && digit > limit % 10)) {
                                std::cerr << "Error: j would move the pointer outside the tape" << std::endl;
                                std::exit(EXIT_FAILURE);
                            }
                            steps = steps * 10 + digit;
                        }
                        ptr += steps;
                        break;
                    }
                    case 'h': {
                        if (i - 1 < 0 || code[i - 1] < '0' || code[i - 1] > '9') {
                            std::cerr << "Error: h requires a nonnegative decimal argument" << std::endl;
                            std::exit(EXIT_FAILURE);
                        }
                        if (ptr == 0) {
                            std::cerr << "Error: h would move the pointer outside the tape" << std::endl;
                            std::exit(EXIT_FAILURE);
                        }
                        const size_t limit = ptr;
                        size_t steps = 0;
                        while (i - 1 >= 0 && code[i - 1] >= '0' && code[i - 1] <= '9') {
                            const size_t digit = code[--i] - '0';
                            if (steps > limit / 10 || (steps == limit / 10 && digit > limit % 10)) {
                                std::cerr << "Error: h would move the pointer outside the tape" << std::endl;
                                std::exit(EXIT_FAILURE);
                            }
                            steps = steps * 10 + digit;
                        }
                        ptr -= steps;
                        break;
                    }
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