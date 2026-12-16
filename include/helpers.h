#pragma once

#include <string>
#include <filesystem>
#include <cstdint>

namespace helpers
{
    std::string trim(const std::string& str);

    std::string readSysFile(const std::filesystem::path& path);

    std::int64_t readSysNumber(const std::filesystem::path& path);
}