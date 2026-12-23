#include <cstddef>
#include <iostream>
#include <string>

int main() {
    std::size_t count = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        // При чтении файла CRLF в Linux символ CR остаётся в конце строки.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::cout << "INPUT " << line << '\n';
        ++count;
    }

    if (std::cin.bad() || !std::cin.eof()) {
        std::cerr << "Read error\n";
        return 1;
    }
    std::cout << "LINES=" << count << '\n';
    return 0;
}
