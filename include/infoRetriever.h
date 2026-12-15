#pragma once

#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace fs = std::filesystem;

//CPU struct
struct cpuCore {
    int logical_id = -1;
    std::string model_name;
    std::string cpu_MHz;
    std::string cache_size;
};

//RAM struct
struct ramInfo {
    long mem_total_kb = 0;
    long mem_available_kb = 0;
    long swap_total_kb = 0;
    long swap_free_kb = 0;
};

// GPU struct
struct gpuInfo {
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

        //helper functions
        static std::string readSysFile(const fs::path& path)
        static std::int64_t readSysNumber(const fs::path& path)


    private:
        
}