// ЛР8: сравнение двух трактовок контракта; не основной workshop.
#include <algorithm>
#include <charconv>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

std::string trim(std::string s) {
    auto start = s.find_first_not_of(' ');
    if (start == std::string::npos) return "";
    return s.substr(start, s.find_last_not_of(' ') - start + 1);
}

std::string classify(std::string line, bool cleanup) {
    if (cleanup) line = trim(line); // гипотеза A: очистить строку и поля
    if (line.empty()) return "EMPTY";
    auto sep = line.find(';');
    if (sep == std::string::npos || line.find(';', sep + 1) != std::string::npos)
        return "FORMAT";
    std::string command = line.substr(0, sep), number = line.substr(sep + 1);
    if (cleanup) { command = trim(command); number = trim(number); }
    if (command.empty() || number.empty()) return "FORMAT";
    if (command != "TEMP") return "COMMAND";
    std::string_view digits(number);
    if (digits.front() == '-') digits.remove_prefix(1);
    if (digits.empty() || !std::all_of(digits.begin(), digits.end(),
        [](char c) { return c >= '0' && c <= '9'; })) return "NUMBER";
    int value = 0;
    auto parsed = std::from_chars(number.data(), number.data() + number.size(), value);
    if (parsed.ec == std::errc::result_out_of_range) return "RANGE";
    if (parsed.ec != std::errc{} || parsed.ptr != number.data() + number.size()) return "NUMBER";
    if (value < -40 || value > 85) return "RANGE";
    return "OK " + std::to_string(value);
}

int main() {
    // Ожидания записаны до выполнения опыта по требованиям 0.2.
    struct Sample { std::string label, input, expected; };
    const std::vector<Sample> cases = {
        {"empty", "", "EMPTY"}, {"spaces", "   ", "FORMAT"},
        {"missing", "TEMP;", "FORMAT"}, {"space value", "TEMP; ", "NUMBER"},
        {"leading space", "TEMP; 85", "NUMBER"},
        {"boundary", "TEMP;85", "OK 85"}, {"above", "TEMP;86", "RANGE"}
    };
    int before = 0, after = 0;
    for (const auto& c : cases) {
        auto a = classify(c.input, true), b = classify(c.input, false);
        before += a != c.expected;
        after += b != c.expected;
        std::cout << c.label << " | " << c.expected << " | " << a << " | " << b << '\n';
    }
    std::cout << "MISMATCHES A=" << before << " B=" << after << '\n';
    return after == 0 ? 0 : 1;
}
