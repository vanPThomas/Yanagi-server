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

    // Establish the initial measurement
    retriever.retrieveCPUUsage();
    std::cout << std::fixed << std::setprecision(2);

    while (true)
    {
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );

        auto usage = retriever.retrieveCPUUsage();

        for (const auto& cpu : usage)
        {
            if (cpu.logical_id == -1)
                std::cout << "Total CPU";
            else
                std::cout << "CPU " << cpu.logical_id;

            if (cpu.utilisation_percent < 0)
                std::cout << ": N/A\n";
            else
                std::cout << ": "
                          << cpu.utilisation_percent
                          << "%\n";
        }

        std::cout << "---------------------\n";
    }
}