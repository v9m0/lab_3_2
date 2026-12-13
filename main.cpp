#include "parity_order.hpp"

#include <algorithm>
#include <cerrno>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

bool read_array(std::istream& input, std::vector<float>& values)
{
    std::string header;
    if (!std::getline(input, header)) {
        return false;
    }
    std::istringstream size_line(header);
    size_line.imbue(std::locale::classic());
    std::string size_token;
    std::string extra;
    if (!(size_line >> size_token) || (size_line >> extra)) {
        return false;
    }

    std::size_t expected_count = 0;
    const char* end = size_token.data() + size_token.size();
    const auto parsed = std::from_chars(size_token.data(), end, expected_count);
    if (parsed.ec != std::errc{} || parsed.ptr != end || expected_count == 0) {
        return false;
    }

    std::string text{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
    std::replace(text.begin(), text.end(), ',', '.');
    std::replace(text.begin(), text.end(), ';', ' ');
    std::istringstream numbers(text);
    numbers.imbue(std::locale::classic());

    for (std::string token; numbers >> token;) {
        char* token_end = nullptr;
        errno = 0;
        const float value = std::strtof(token.c_str(), &token_end);
        if (values.size() == expected_count || token_end != token.data() + token.size()
            || (errno == ERANGE && std::isinf(value))) {
            return false;
        }
        values.push_back(value);
    }
    return values.size() == expected_count;
}

int main(int argc, char* argv[])
{
    if (argc > 2) {
        std::cerr << "Usage: lab32 [input_file]\n";
        return 1;
    }

    const char* path = argc == 2 ? argv[1] : "input_one_array.txt";
    std::ifstream input(path);
    if (!input) {
        std::cerr << "Cannot open " << path << '\n';
        return 1;
    }

    std::vector<float> values;
    if (!read_array(input, values)) {
        std::cerr << "Invalid input in " << path << ": expected a positive size and that many float values.\n";
        return 1;
    }

    std::vector<float> result(values.size());
    const int status = reorder_by_index_parity(values.data(), result.data(), values.size());
    if (status != 0) {
        return status;
    }

    std::cout.imbue(std::locale::classic());
    std::cout << result.size() << '\n' << std::setprecision(std::numeric_limits<float>::max_digits10);
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i != 0) {
            std::cout << ';';
        }
        std::cout << result[i];
    }
    std::cout << '\n';
    return std::cout ? 0 : 1;
}
