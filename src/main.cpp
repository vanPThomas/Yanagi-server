// #include "server.h"
// #include <iostream>

// int main()
// {
//     std::cout << "Yanagi booting...\n";
//     int PORT = 9001;
//     int maxClients = 5;

//     std::cout << "Listening for connections on port " << PORT.cstr() << ".\n";

//     Server server(PORT, maxClients);

//     server.run();
// }

#include "infoRetriever.h"

#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>

int main()
{
    InfoRetriever retriever;

    // CPU usage requires two measurements.
    retriever.retrieveCPUUsage();
    std::this_thread::sleep_for(std::chrono::seconds(1));

    std::cout << std::fixed << std::setprecision(2);

    auto printValue = [](const char* label, auto value, const char* unit)
    {
        std::cout << label << ": ";

        if (value == -1)
            std::cout << "N/A\n";
        else
            std::cout << value << unit << '\n';
    };

    auto printText = [](const char* label, const std::string& value)
    {
        std::cout << label << ": "
                  << (value.empty() ? "N/A" : value) << '\n';
    };

    // CPU information
    std::cout << "\n=== CPU INFORMATION ===\n";

    auto cores = retriever.retrieveCPUInfo();

    for (const auto& cpu : cores)
    {
        std::cout << "\nCPU " << cpu.logical_id << '\n';

        printText("Model", cpu.model_name);
        printText("Frequency (MHz)", cpu.cpu_MHz);
        printText("Cache", cpu.cache_size);
    }

    // CPU utilisation
    std::cout << "\n=== CPU UTILISATION ===\n";

    auto usage = retriever.retrieveCPUUsage();

    for (const auto& cpu : usage)
    {
        if (cpu.logical_id == -1)
            std::cout << "Total CPU: ";
        else
            std::cout << "CPU " << cpu.logical_id << ": ";

        if (cpu.utilisation_percent < 0)
            std::cout << "N/A\n";
        else
            std::cout << cpu.utilisation_percent << "%\n";
    }

    // RAM information
    std::cout << "\n=== RAM INFORMATION ===\n";

    auto ram = retriever.retrieveRAMInfo();

    printValue("RAM total", ram.mem_total_kb, " KiB");
    printValue("RAM available", ram.mem_available_kb, " KiB");
    printValue("Swap total", ram.swap_total_kb, " KiB");
    printValue("Swap free", ram.swap_free_kb, " KiB");

    // GPU information
    std::cout << "\n=== GPU INFORMATION ===\n";

    auto gpus = retriever.retrieveGPUInfo();

    if (gpus.empty())
        std::cout << "No PCI display controllers found.\n";

    for (const auto& gpu : gpus)
    {
        std::cout << '\n';

        printText("PCI address", gpu.pci_address);
        printText("Vendor ID", gpu.vendor_id);
        printText("Device ID", gpu.device_id);
        printText("Vendor", gpu.vendor_name);
        printText("Model", gpu.model_name);
        printText("Driver", gpu.driver);

        printValue("Utilisation", gpu.utilisation_percent, "%");
        printValue("Clock", gpu.clock_mhz, " MHz");
        printValue("VRAM total", gpu.vram_total_bytes, " bytes");
        printValue("VRAM used", gpu.vram_used_bytes, " bytes");
        printValue("Temperature", gpu.temperature_c, " C");
        printValue("Fan speed", gpu.fan_rpm, " RPM");
        printValue("Power", gpu.power_watts, " W");
    }

    return 0;
}