#include "MemoryMonitor.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool MemoryMonitor::readMemoryInfo()
{
	bool foundTotal = false;
	bool foundAvailable = false;

	std::ifstream memFile("/proc/meminfo");

	if (!memFile.is_open())
	{
	    return false;
	}
	std::string line;

	while (std::getline(memFile, line))
	{
		std::istringstream iss(line);

		std::string key;
		unsigned long long value;

		iss >> key >> value;

		if (key == "MemTotal:")
		{
		    totalMemoryKB = value;
		    foundTotal = true;
		}
		else if (key == "MemAvailable:")
		{
		    availableMemoryKB = value;
		    foundAvailable = true;
		}		
	}
	if (!foundTotal || !foundAvailable || totalMemoryKB == 0)
	{
		return false;
	}	
	usedMemoryPerc = (static_cast<double>(totalMemoryKB - availableMemoryKB) / totalMemoryKB) * 100;
	
	return true;

}


double MemoryMonitor::getUsedMemoryPerc() const
{
    return usedMemoryPerc;
}

unsigned long long MemoryMonitor::getTotalMemory() const
{
	return totalMemoryKB;
}
unsigned long long MemoryMonitor::getAvailableMemory() const
{
	return availableMemoryKB;
}