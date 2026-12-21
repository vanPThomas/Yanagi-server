#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <array>
#include <map>
#include <sstream>
#include <cstddef>

// CPU struct
struct cpuCore
{
    int logical_id = -1;
    std::string model_name;
    std::string cpu_MHz;
    std::string cache_size;
};

// CPU utilisation struct
struct cpuUsage
{
    int logical_id = -1;
    double utilisation_percent = -1.0;
};

// RAM struct
struct ramInfo
{
    std::int64_t mem_total_kb = 0;
    std::int64_t mem_available_kb = 0;
    std::int64_t swap_total_kb = 0;
    std::int64_t swap_free_kb = 0;
};

// GPU struct
struct gpuInfo
{
    std::string pci_address;
    std::string vendor_id;
    std::string device_id;
    std::string vendor_name;
    std::string model_name;
    std::string driver;

    int utilisation_percent = -1;
    int clock_mhz = -1;

    std::int64_t vram_total_bytes = -1;
    std::int64_t vram_used_bytes = -1;

    double temperature_c = -1.0;
    int fan_rpm = -1;
    double power_watts = -1.0;
};

class InfoRetriever
{
public:
    std::vector<cpuCore> retrieveCPUInfo();
    ramInfo retrieveRAMInfo();
    std::vector<gpuInfo> retrieveGPUInfo();

    std::vector<cpuUsage> retrieveCPUUsage();

private:
    using CpuTimes = std::array<std::uint64_t, 8>;

    std::map<int, CpuTimes> previousCpuTimes;
};
