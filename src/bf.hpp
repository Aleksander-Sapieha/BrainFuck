#pragma once
#include <string>

namespace bf {
    class Interpreter {
    public:
        [[ noreturn ]] void run(const std::string& code);
    };
}