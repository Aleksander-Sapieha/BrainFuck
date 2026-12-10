// Main entry point for the BrainFuck interpreter program, implemented in C++ with no standard library or other dependencies.

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#define EOF -1

typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned long size_t;
typedef struct _FILE FILE;

namespace syscalls{
    long syscall1(
        long number,
        long arg1
    ) {
        long ret;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1)
            : "rcx", "r11", "memory"
        );
        return ret;
    }
    long syscall3(
        long number,
        long arg1,
        long arg2,
        long arg3
    ) {
        long ret;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3)
            : "rcx", "r11", "memory"
        );
        return ret;
    }

    long syscall4(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3), "r"(arg4_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    }

    long syscall5(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4,
        long arg5
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        register long arg5_reg asm("r8") = arg5;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3),
            "r"(arg4_reg), "r"(arg5_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    }
}

namespace bfio{
    void write(char* b) {
        syscalls::syscall3(1, 1, (long)b, 1);
    }

    void writeerr(char* b) {
        syscalls::syscall3(2, 2, (long)b, 1);
    }

    void in(byte* b) {
        syscalls::syscall3(0, 0, (long)b, 1);
    }

    void exit(int status) {
        syscalls::syscall1(60, status);
    }

    void to_string(int value, char* buffer) {
        if (value == 0) {
            buffer[0] = '0';
            buffer[1] = '\0';
            return;
        }
        int pos = 0;
        if (value < 0) {
            buffer[pos++] = '-';
            value = -value;
        }
        int start = pos;
        while (value > 0) {
            buffer[pos++] = '0' + (value % 10);
            value /= 10;
        }
        for (int i = start, j = pos - 1; i < j; ++i, --j) {
            char tmp = buffer[i];
            buffer[i] = buffer[j];
            buffer[j] = tmp;
        }
        buffer[pos] = '\0';
    }

    size_t strlen(const char* str) {
        size_t len = 0;
        while (str[len] != '\0') ++len;
        return len;
    }

    int fgetc(FILE* file) {
        return syscalls::syscall3(0, 0, (long)file, 1);
    }

    FILE* fopen(const char* pathname, const char* mode) {
        return (FILE*)syscalls::syscall4(2, 2, (long)pathname, (long)mode, 0);
    }

    void fclose(FILE* file) {
        syscalls::syscall1(3, (long)file);
    }

    void* realloc(void* ptr, size_t size) {
        return (void*)syscalls::syscall3(9, (long)ptr, size, 0);
    }

    void* malloc(size_t size) {
        return (void*)syscalls::syscall3(9, 0, size, 0);
    }
}

namespace bf {
    template<typename T>
    class vector{
    private:
        T* data;
        size_t sz;
    public:
        vector(size_t n, T value) : sz(n) {
            data = new T[n];
            for (size_t i = 0; i < n; ++i) data[i] = value;
        }
        ~vector() { delete[] data; }
        T& operator[](size_t index) { return data[index]; }
        const T& operator[](size_t index) const { return data[index]; }
        size_t size() const { return sz; }
    };
    void run(const char* code) {
            bf::vector<unsigned char> tape(30000, 0);
            size_t ptr = 0;
            for (size_t i = 0; code[i] != '\0'; ++i) {
                switch (code[i]) {
                    case '>': ++ptr; break;
                    case '<': --ptr; break;
                    case '+': ++tape[ptr]; break;
                    case '-': --tape[ptr]; break;
                    case '.': bfio::write((char*)&tape[ptr]); break;
                    case ',': bfio::in(&tape[ptr]); break;
                    case '@': bfio::exit(EXIT_SUCCESS); break;
                    case '#': {
                        char buffer[12];
                        bfio::to_string(static_cast<int>(tape[ptr]), buffer);
                        bfio::write(buffer);
                        break;
                    }
                    case '?': tape[ptr] = 0; break;
                    case '!': bfio::exit(EXIT_FAILURE); break;
                    case 'j': {
                        if (i + 1 >= bfio::strlen(code) || code[i + 1] < '0' || code[i + 1] > '9') {
                            bfio::writeerr((char*)"Error: j requires a nonnegative decimal argument\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        if (ptr >= 30000) {
                            bfio::writeerr((char*)"Error: j would move the pointer outside the tape\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        const size_t limit = 30000 - 1 - ptr;
                        size_t steps = 0;
                        while (i + 1 < bfio::strlen(code) && code[i + 1] >= '0' && code[i + 1] <= '9') {
                            const size_t digit = code[++i] - '0';
                            if (steps > limit / 10 || (steps == limit / 10 && digit > limit % 10)) {
                                bfio::writeerr((char*)"Error: j would move the pointer outside the tape\n");
                                bfio::exit(EXIT_FAILURE);
                            }
                            steps = steps * 10 + digit;
                        }
                        ptr += steps;
                        break;
                    }
                    case 'h': {
                        if (i - 1 < 0 || code[i - 1] < '0' || code[i - 1] > '9') {
                            bfio::writeerr((char*)"Error: h requires a nonnegative decimal argument\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        if (ptr == 0) {
                            bfio::writeerr((char*)"Error: h would move the pointer outside the tape\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        const size_t limit = ptr;
                        size_t steps = 0;
                        while (i - 1 >= 0 && code[i - 1] >= '0' && code[i - 1] <= '9') {
                            const size_t digit = code[--i] - '0';
                            if (steps > limit / 10 || (steps == limit / 10 && digit > limit % 10)) {
                                bfio::writeerr((char*)"Error: h would move the pointer outside the tape\n");
                                bfio::exit(EXIT_FAILURE);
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
        bfio::writeerr((char*)"Usage: ");
        bfio::writeerr(argv[0]);
        bfio::writeerr((char*)" <file.bf>\n");
        return 1;
    }

    // Open the BrainFuck file
    FILE* file = bfio::fopen(argv[1], "r");
    if (!file) {
        bfio::writeerr((char*)"Error: Could not open file ");
        bfio::writeerr(argv[1]);
        bfio::writeerr((char*)"\n") ;
        return EXIT_FAILURE;
    }

    // Read the file contents into a string
    char* code = (char*)bfio::malloc(1);
    char c;
    while ((c = bfio::fgetc(file)) != EOF) {
        size_t len = bfio::strlen(code);
        code = (char*)bfio::realloc(code, len + 2);
        code[len] = c;
        code[len + 1] = '\0';
    }
    bfio::fclose(file);

    
    bf::run(code);

    return EXIT_SUCCESS;
}