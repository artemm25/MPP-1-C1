// Учебный пример ЛР7. Самостоятельная проверка правила, не основной workshop.
#include <iostream>

const char* validate(int value) {
    return (value >= -40 && value <= 85) ? "OK" : "ERR RANGE";
}

int main() {
    for (int value : {85, 86, -40, -41}) {
        std::cout << value << " -> " << validate(value) << '\n';
    }
}
