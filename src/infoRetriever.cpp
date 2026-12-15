#include "infoRetriever.h"

// Gather and return CPU info in the form of a cpu core struct
std::vector<cpuCore> infoRetriever::retrieveCPUInfo()
{
    std::vector<cpuCore> cores;
    std::ifstream in("/proc/cpuinfo");
    if (!in)
    {
        std::cerr << "Can't locate CPU info\n";
        return cores;
    }

    cpuCore current;
    std::string line;

    auto flush = [&]()
    {
        if (current.logical_id >= 0)
            cores.push_back(std::move(current));
        current = cpuCore{};
    };

    while (std::getline(in, line))
    {
        if (line.empty())
        {
            flush();
            continue;
        }

        auto pos = line.find(':');
        if (pos == std::string::npos)
            continue;

        std::string key   = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));

        if (key == "processor")
            current.logical_id = std::stoi(value);
        else if (key == "model name")
            current.model_name = value;
        else if (key == "cpu MHz")
            current.cpu_MHz = value;
        else if (key == "cache size")
            current.cache_size = value;
    }
    flush();
    return cores;
}


// retrieve RAM info
ramInfo infoRetriever::retrieveRAMInfo()
{
    ramInfo ram;
    std::ifstream in("/proc/meminfo");
    if (!in) {
        std::cerr << "Can't locate RAM info\n";
        return ram;
    }

    std::string line;
    while (std::getline(in, line)) {
        auto pos = line.find(':');
        if (pos == std::string::npos)
            continue;

        std::string key   = trim(line.substr(0, pos));
        std::string value = trim(line.substr(pos + 1));
        long kb = std::stol(value);

        if (key == "MemTotal")         ram.mem_total_kb = kb;
        else if (key == "MemAvailable") ram.mem_available_kb = kb;
        else if (key == "SwapTotal")   ram.swap_total_kb = kb;
        else if (key == "SwapFree")    ram.swap_free_kb = kb;
    }
    return ram;
}

std::vector<gpuInfo> InfoRetriever::retrieveGPUInfo()
{
    std::vector<gpuInfo> gpus;

    const fs::path pciPath = "/sys/bus/pci/devices";

    std::error_code ec;

    for (fs::directory_iterator it(pciPath, ec), end;
         !ec && it != end;
         it.increment(ec))
    {
        const fs::path device = it->path();

        std::string deviceClass =
            readSysFile(device / "class");

        // PCI class 03: Display controllers
        if (deviceClass.compare(0, 4, "0x03") != 0)
            continue;

        gpuInfo gpu;

        gpu.pci_address = device.filename().string();

        gpu.vendor_id =
            readSysFile(device / "vendor");

        gpu.device_id =
            readSysFile(device / "device");

        // Identify vendor
        if (gpu.vendor_id == "0x10de")
            gpu.vendor_name = "NVIDIA";
        else if (gpu.vendor_id == "0x1002")
            gpu.vendor_name = "AMD";
        else if (gpu.vendor_id == "0x8086")
            gpu.vendor_name = "Intel";
        else
            gpu.vendor_name = "Unknown";

        // Retrieve driver name
        std::error_code driverError;

        fs::path driverPath = fs::read_symlink(
            device / "driver", driverError
        );

        if (!driverError)
            gpu.driver = driverPath.filename().string();

        // GPU utilisation (where supported)
        gpu.utilisation_percent = static_cast<int>(
            readSysNumber(device / "gpu_busy_percent")
        );

        // VRAM (primarily AMDGPU)
        gpu.vram_total_bytes =
            readSysNumber(device / "mem_info_vram_total");

        gpu.vram_used_bytes =
            readSysNumber(device / "mem_info_vram_used");

        // Hardware monitoring
        const fs::path hwmonPath = device / "hwmon";

        std::error_code hwmonError;

        for (fs::directory_iterator hw(hwmonPath, hwmonError),
             hwEnd;
             !hwmonError && hw != hwEnd;
             hw.increment(hwmonError))
        {
            const fs::path sensor = hw->path();

            // Temperature in millidegrees Celsius
            auto temp = readSysNumber(
                sensor / "temp1_input"
            );

            if (temp != -1)
                gpu.temperature_c = temp / 1000.0;

            // Fan speed
            auto fan = readSysNumber(
                sensor / "fan1_input"
            );

            if (fan >= 0)
                gpu.fan_rpm = static_cast<int>(fan);

            // Power in microwatts
            auto power = readSysNumber(
                sensor / "power1_average"
            );

            if (power < 0)
                power = readSysNumber(
                    sensor / "power1_input"
                );

            if (power >= 0)
                gpu.power_watts = power / 1000000.0;
        }

        gpus.push_back(gpu);
    }

    return gpus;
}

// Read a single line from a system file
static std::string InfoRetriever::readSysFile(const fs::path& path)
{
    std::ifstream in(path);
    std::string value;

    if (std::getline(in, value))
        return value;

    return "";
}

// Read a numerical value from a system file
static std::int64_t InfoRetriever::readSysNumber(const fs::path& path)
{
    std::ifstream in(path);
    std::int64_t value;

    if (in >> value)
        return value;

    return -1;
}