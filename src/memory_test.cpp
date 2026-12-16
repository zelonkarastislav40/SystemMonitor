#include "MemoryMonitor.h"
#include "CPUmonitor.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>

int main()
{
    MemoryMonitor monitor;
    CPUmonitor cpuMonitor;
    using namespace std::chrono_literals;


    if(!cpuMonitor.readCpuInfo() || !cpuMonitor.calculateValues()){
        return 1;
    }
    
    std::this_thread::sleep_for(1000ms);
    while(true){       
        if (!monitor.readMemoryInfo() || !cpuMonitor.readCpuInfo() || !cpuMonitor.calculateValues())
        {
            return 1;
        }
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Total RAM: " << monitor.getTotalMemory() / static_cast<double>(1024)  / 1024 << " GiB" << std::endl;
        std::cout << "Available RAM: " << monitor.getAvailableMemory()  / static_cast<double>(1024)  / 1024  << " GiB" << std::endl;
        std::cout << "Used RAM: " << (monitor.getTotalMemory() - monitor.getAvailableMemory())  / static_cast<double>(1024)  / 1024 << " GiB" << std::endl;
        std::cout << "RAM Usage: " << monitor.getUsedMemoryPerc() << " %\n";
         std::cout << "CPU Usage: " << cpuMonitor.getCpuUsage() << " %\n";
        std::this_thread::sleep_for(2250ms);
        std::cout << "\033[2J";
        std::cout << "\033[H";
    }
    return 0;
}