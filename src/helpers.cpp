#include "helpers.h"

#include <fstream>

namespace helpers
{
    // Remove leading and trailing whitespace
    std::string trim(const std::string& str)
    {
        const auto first = str.find_first_not_of(" \t\r\n");

        if (first == std::string::npos)
            return "";

        const auto last = str.find_last_not_of(" \t\r\n");

        return str.substr(first, last - first + 1);
    }

    // Read a single line from a system file
    std::string readSysFile(
        const std::filesystem::path& path)
    {
        std::ifstream in(path);
        std::string value;

        if (std::getline(in, value))
            return trim(value);

        return "";
    }

    // Read a numerical value from a system file
    std::int64_t readSysNumber(
        const std::filesystem::path& path)
    {
        std::ifstream in(path);
        std::int64_t value;

        if (in >> value)
            return value;

        return -1;
    }
}